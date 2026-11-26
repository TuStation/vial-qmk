// Copyright 2026 TuStation
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include_next <mcuconf.h>

// Enable PWM timers for the backlight and indicator LEDs.
#undef CH32F20x_PWM_USE_TIM2
#define CH32F20x_PWM_USE_TIM2 TRUE
#undef CH32F20x_PWM_USE_TIM3
#define CH32F20x_PWM_USE_TIM3 TRUE
