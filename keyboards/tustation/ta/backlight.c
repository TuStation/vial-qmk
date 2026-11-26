// Copyright 2026 TuStation
// SPDX-License-Identifier: GPL-2.0-or-later

#include "quantum.h"
#include "hal.h"

/* TIM2 full remap: CH1/PA15 and CH2/PB3. */
#define TA_COMMON_TIM2_CH1_PIN A15
#define TA_COMMON_TIM2_CH2_PIN B3

/* TIM3 partial remap: CH1/PB4, CH2/PB5, CH3/PB0 and CH4/PB1. */
#define TA_COMMON_TIM3_CH1_PIN B4
#define TA_COMMON_TIM3_CH2_PIN B5
#define TA_COMMON_TIM3_CH3_PIN B0
#define TA_COMMON_TIM3_CH4_PIN B1

/* Set to 0 when TIM2 CH2/PB3 is a normal backlight LED instead of Caps Lock. */
#ifndef TA_BACKLIGHT_TIM2_CH2_IS_CAPS_LED
#    define TA_BACKLIGHT_TIM2_CH2_IS_CAPS_LED 1
#endif

#define TA_BACKLIGHT_PWM_FREQUENCY 6400000U
#define TA_BACKLIGHT_PWM_PERIOD    256U

#if defined(TA_STARTUP_LED_PIN)
#    if !defined(TA_STARTUP_LED_ON_STATE)
#        define TA_STARTUP_LED_ON_STATE 0
#    endif

static void tu_set_startup_led(bool enabled)
{
#    if TA_STARTUP_LED_ON_STATE
    if (enabled) {
        palSetPad(PAL_PORT(TA_STARTUP_LED_PIN), PAL_PAD(TA_STARTUP_LED_PIN));
    } else {
        palClearPad(PAL_PORT(TA_STARTUP_LED_PIN), PAL_PAD(TA_STARTUP_LED_PIN));
    }
#    else
    if (enabled) {
        palClearPad(PAL_PORT(TA_STARTUP_LED_PIN), PAL_PAD(TA_STARTUP_LED_PIN));
    } else {
        palSetPad(PAL_PORT(TA_STARTUP_LED_PIN), PAL_PAD(TA_STARTUP_LED_PIN));
    }
#    endif
}
#endif

void keyboard_pre_init_kb(void)
{
    uint32_t mapr = AFIO->PCFR1;

    mapr = (mapr & ~(AFIO_PCFR1_TIM2_REMAP | AFIO_PCFR1_TIM3_REMAP)) |
           AFIO_PCFR1_TIM2_REMAP_FULLREMAP |
           AFIO_PCFR1_TIM3_REMAP_PARTIALREMAP;

#if !defined(TA_KEEP_SWD)
    /* Release PA13/PA14 from SWJ before the matrix configures them as GPIOs. */
    mapr = (mapr & ~AFIO_PCFR1_SWJ_CFG) | AFIO_PCFR1_SWJ_CFG_DISABLE;
#endif
    AFIO->PCFR1 = mapr;

#if defined(TA_STARTUP_LED_PIN)
    palSetPadMode(PAL_PORT(TA_STARTUP_LED_PIN), PAL_PAD(TA_STARTUP_LED_PIN), PAL_MODE_OUTPUT_PUSHPULL);
    tu_set_startup_led(true);
#endif

    keyboard_pre_init_user();
}

static PWMConfig tu_tim2_pwm_config = {
    .frequency = TA_BACKLIGHT_PWM_FREQUENCY,
    .period    = TA_BACKLIGHT_PWM_PERIOD,
};

static PWMConfig tu_tim3_pwm_config = {
    .frequency = TA_BACKLIGHT_PWM_FREQUENCY,
    .period    = TA_BACKLIGHT_PWM_PERIOD,
};

static bool tu_pwm_ready;
static bool tu_caps_lock;

#ifdef BACKLIGHT_BREATHING
static virtual_timer_t tu_breathing_vt;
static uint8_t         tu_breathing_phase;
#endif

static void tu_set_caps_lock(bool enabled)
{
#if TA_BACKLIGHT_TIM2_CH2_IS_CAPS_LED
    if (!tu_pwm_ready) {
        return;
    }

    if (enabled) {
        pwmEnableChannel(&PWMD2, 1U, TA_BACKLIGHT_PWM_PERIOD);
    } else {
        pwmDisableChannel(&PWMD2, 1U);
    }
#else
    (void)enabled;
#endif
}

static void tu_set_backlight_width(pwmcnt_t width)
{
    if (width == 0U) {
        pwmDisableChannel(&PWMD2, 0U);
#if !TA_BACKLIGHT_TIM2_CH2_IS_CAPS_LED
        pwmDisableChannel(&PWMD2, 1U);
#endif
        pwmDisableChannel(&PWMD3, 0U);
        pwmDisableChannel(&PWMD3, 1U);
        pwmDisableChannel(&PWMD3, 2U);
        pwmDisableChannel(&PWMD3, 3U);
        return;
    }

    pwmEnableChannel(&PWMD2, 0U, width);
#if !TA_BACKLIGHT_TIM2_CH2_IS_CAPS_LED
    pwmEnableChannel(&PWMD2, 1U, width);
#endif
    pwmEnableChannel(&PWMD3, 0U, width);
    pwmEnableChannel(&PWMD3, 1U, width);
    pwmEnableChannel(&PWMD3, 2U, width);
    pwmEnableChannel(&PWMD3, 3U, width);
}

#ifdef BACKLIGHT_BREATHING
static void tu_set_backlight_width_i(pwmcnt_t width)
{
    if (width == 0U) {
        pwmDisableChannelI(&PWMD2, 0U);
#if !TA_BACKLIGHT_TIM2_CH2_IS_CAPS_LED
        pwmDisableChannelI(&PWMD2, 1U);
#endif
        pwmDisableChannelI(&PWMD3, 0U);
        pwmDisableChannelI(&PWMD3, 1U);
        pwmDisableChannelI(&PWMD3, 2U);
        pwmDisableChannelI(&PWMD3, 3U);
        return;
    }

    pwmEnableChannelI(&PWMD2, 0U, width);
#if !TA_BACKLIGHT_TIM2_CH2_IS_CAPS_LED
    pwmEnableChannelI(&PWMD2, 1U, width);
#endif
    pwmEnableChannelI(&PWMD3, 0U, width);
    pwmEnableChannelI(&PWMD3, 1U, width);
    pwmEnableChannelI(&PWMD3, 2U, width);
    pwmEnableChannelI(&PWMD3, 3U, width);
}
#endif

static pwmcnt_t tu_backlight_width(uint8_t level)
{
    if (level > BACKLIGHT_LEVELS) {
        level = BACKLIGHT_LEVELS;
    }

    return (pwmcnt_t)(((uint32_t)TA_BACKLIGHT_PWM_PERIOD * level) / BACKLIGHT_LEVELS);
}

void backlight_init_ports(void)
{
    palSetPadMode(PAL_PORT(TA_COMMON_TIM2_CH1_PIN), PAL_PAD(TA_COMMON_TIM2_CH1_PIN), PAL_MODE_ALTERNATE_PUSHPULL);
    palSetPadMode(PAL_PORT(TA_COMMON_TIM2_CH2_PIN), PAL_PAD(TA_COMMON_TIM2_CH2_PIN), PAL_MODE_ALTERNATE_PUSHPULL);
    palSetPadMode(PAL_PORT(TA_COMMON_TIM3_CH1_PIN), PAL_PAD(TA_COMMON_TIM3_CH1_PIN), PAL_MODE_ALTERNATE_PUSHPULL);
    palSetPadMode(PAL_PORT(TA_COMMON_TIM3_CH2_PIN), PAL_PAD(TA_COMMON_TIM3_CH2_PIN), PAL_MODE_ALTERNATE_PUSHPULL);
    palSetPadMode(PAL_PORT(TA_COMMON_TIM3_CH3_PIN), PAL_PAD(TA_COMMON_TIM3_CH3_PIN), PAL_MODE_ALTERNATE_PUSHPULL);
    palSetPadMode(PAL_PORT(TA_COMMON_TIM3_CH4_PIN), PAL_PAD(TA_COMMON_TIM3_CH4_PIN), PAL_MODE_ALTERNATE_PUSHPULL);

    tu_tim2_pwm_config.channels[0].mode = PWM_OUTPUT_ACTIVE_HIGH;
    tu_tim2_pwm_config.channels[1].mode = PWM_OUTPUT_ACTIVE_LOW;
    tu_tim3_pwm_config.channels[0].mode = PWM_OUTPUT_ACTIVE_LOW;
    tu_tim3_pwm_config.channels[1].mode = PWM_OUTPUT_ACTIVE_LOW;
    tu_tim3_pwm_config.channels[2].mode = PWM_OUTPUT_ACTIVE_LOW;
    tu_tim3_pwm_config.channels[3].mode = PWM_OUTPUT_ACTIVE_LOW;

    pwmStart(&PWMD2, &tu_tim2_pwm_config);
    pwmStart(&PWMD3, &tu_tim3_pwm_config);
    tu_pwm_ready = true;

#ifdef BACKLIGHT_BREATHING
    chVTObjectInit(&tu_breathing_vt);
#endif
    tu_set_backlight_width(0U);
    tu_set_caps_lock(tu_caps_lock || host_keyboard_led_state().caps_lock);
}

void backlight_set(uint8_t level)
{
    if (tu_pwm_ready) {
        tu_set_backlight_width(tu_backlight_width(level));
    }
}

void backlight_task(void)
{
}

bool led_update_kb(led_t led_state)
{
    const bool result = led_update_user(led_state);

    if (result) {
        tu_caps_lock = led_state.caps_lock;
        tu_set_caps_lock(tu_caps_lock);
    }

    return result;
}

#ifdef BACKLIGHT_BREATHING
static void tu_breathing_callback(virtual_timer_t *vtp, void *arg)
{
    const uint8_t  phase = tu_breathing_phase++ & 0x7FU;
    const uint16_t scale = (phase < 64U) ? (phase * 4U) : ((128U - phase) * 4U);
    const pwmcnt_t width = (pwmcnt_t)(((uint32_t)tu_backlight_width(get_backlight_level()) * scale) / 256U);

    (void)vtp;
    (void)arg;

    chSysLockFromISR();
    tu_set_backlight_width_i(width);
    chSysUnlockFromISR();
}

bool is_breathing(void)
{
    return chVTIsArmed(&tu_breathing_vt);
}

void breathing_enable(void)
{
    uint16_t interval = ((uint16_t)get_breathing_period() * 1000U) / 128U;

    if (interval == 0U) {
        interval = 1U;
    }
    tu_breathing_phase = 0U;
    chVTSetContinuous(&tu_breathing_vt, TIME_MS2I(interval), tu_breathing_callback, NULL);
}

void breathing_disable(void)
{
    chVTReset(&tu_breathing_vt);
    backlight_set(get_backlight_level());
}

void breathing_pulse(void)
{
    backlight_set(is_backlight_enabled() ? 0U : get_backlight_level());
    wait_ms(10);
    backlight_set(is_backlight_enabled() ? get_backlight_level() : 0U);
}
#endif
