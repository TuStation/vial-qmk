/*
 * Board initialization for CH32F203 with the CH32duino bootloader.
 */

#include <hal.h>
#include "bootloader.h"

#if HAL_USE_PAL || defined(__DOXYGEN__)
const PALConfig pal_default_config = {0};
#endif

__attribute__((weak)) void enter_bootloader_mode_if_requested(void) {}

void __early_init(void) {
    enter_bootloader_mode_if_requested();
    ch32f20x_clock_init();
}

void boardInit(void) {
    /* Match the STM32duino board: arm persistent DFU before any reset.
     * mcu_reset() replaces this with the instant-application marker. */
    RCC->APB1PCENR |= RCC_BKPEN | RCC_PWREN;
    PWR->CTLR |= PWR_CTLR_DBP;
    BKP->DATAR10 = RTC_BOOTLOADER_FLAG;
    PWR->CTLR &= ~PWR_CTLR_DBP;
}

/* Override the STM32duino weak reset to enable CH32 backup-domain writes. */
void mcu_reset(void) {
    RCC->APB1PCENR |= RCC_BKPEN | RCC_PWREN;
    PWR->CTLR |= PWR_CTLR_DBP;
    BKP->DATAR10 = RTC_BOOTLOADER_JUST_UPLOADED;
    PWR->CTLR &= ~PWR_CTLR_DBP;
    NVIC_SystemReset();
}
