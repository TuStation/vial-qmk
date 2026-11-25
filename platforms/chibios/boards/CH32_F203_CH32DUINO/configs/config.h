// Copyright 2026 TuStation
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

// Register-name compatibility for the upstream STM32duino weak reset code.
#define DR10 DATAR10

// Maple/STM32duino protocol, shared with the CH32F203 bootloader.
#define RTC_BOOTLOADER_FLAG          0x424C
#define RTC_BOOTLOADER_JUST_UPLOADED 0x424D
