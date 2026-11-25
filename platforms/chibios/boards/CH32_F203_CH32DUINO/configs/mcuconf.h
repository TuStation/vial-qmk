// Copyright 2024 TuStation
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

/*
 * CH32F20x MCU configuration.
 * No base mcuconf.h exists for WCH chips — all config is here.
 */

#define CH32F20x_MCUCONF

/*
 * HAL driver system settings.
 */
#define CH32F20x_NO_INIT                       FALSE
/* TRUE uses the 8MHz crystal; FALSE falls back to the internal 8MHz HSI. */
#define CH32F20x_HSE_ENABLED                   TRUE
#define CH32F20x_SW                            RCC_SW_PLL
#define CH32F20x_PLLMUL_VALUE                  12
#define CH32F20x_HPRE                          RCC_HPRE_DIV1
#define CH32F20x_PPRE1                         RCC_PPRE1_DIV2
#define CH32F20x_PPRE2                         RCC_PPRE2_DIV1
#define CH32F20x_ADCPRE                        RCC_ADCPRE_DIV8
#define CH32F20x_USBPRE                        RCC_USBPRE_DIV2

/*
 * USB driver system settings.
 */
#define CH32F20x_USB_USE_USB1                  TRUE

/*
 * GPT driver system settings.
 */
#define CH32F20x_GPT_USE_TIM1                  FALSE
#define CH32F20x_GPT_USE_TIM2                  FALSE
#define CH32F20x_GPT_USE_TIM3                  FALSE
#define CH32F20x_GPT_USE_TIM4                  FALSE

/*
 * PWM driver system settings.
 */
#define CH32F20x_PWM_USE_TIM1                  FALSE
#define CH32F20x_PWM_USE_TIM2                  FALSE
#define CH32F20x_PWM_USE_TIM3                  FALSE
#define CH32F20x_PWM_USE_TIM4                  FALSE

/*
 * SPI driver system settings.
 */
#define CH32F20x_SPI_USE_SPI1                  FALSE
#define CH32F20x_SPI_USE_SPI2                  FALSE
#define CH32F20x_SPI_USE_SPI3                  FALSE
