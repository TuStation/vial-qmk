// Copyright 2026 TuStation
// SPDX-License-Identifier: GPL-2.0-or-later

#include <hal.h>

#ifdef TUSTATION_DISABLE_SWD
void board_init(void) {
    /* Release PA13 and PA14 for GPIO use before matrix initialization. */
    AFIO->PCFR1 = (AFIO->PCFR1 & ~AFIO_PCFR1_SWJ_CFG) | AFIO_PCFR1_SWJ_CFG_DISABLE;
}
#endif
