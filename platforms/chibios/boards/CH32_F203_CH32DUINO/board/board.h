/*
 * Setup for a WCH CH32F203 board with the CH32duino bootloader.
 */

#ifndef _BOARD_H_
#define _BOARD_H_

/* Include CH32F20x CMSIS header early — needed by ChibiOS ARMv7-M port */
#include "ch32f20x.h"

#define BOARD_CH32_F203_CH32DUINO
#define BOARD_NAME "WCH CH32F203 CH32duino board"

#define CH32F20x_HSECLK 8000000UL

/* GPIO pin assignments */
#define GPIOA_PIN0   0
#define GPIOA_PIN1   1
#define GPIOA_PIN2   2
#define GPIOA_PIN3   3
#define GPIOA_PIN4   4
#define GPIOA_PIN5   5
#define GPIOA_PIN6   6
#define GPIOA_PIN7   7
#define GPIOA_PIN8   8
#define GPIOA_PIN9   9
#define GPIOA_PIN10  10
#define GPIOA_PIN11  11
#define GPIOA_PIN12  12
#define GPIOA_PIN13  13
#define GPIOA_PIN14  14
#define GPIOA_PIN15  15

#define GPIOB_PIN0   0
#define GPIOB_PIN1   1
#define GPIOB_PIN2   2
#define GPIOB_PIN3   3
#define GPIOB_PIN4   4
#define GPIOB_PIN5   5
#define GPIOB_PIN6   6
#define GPIOB_PIN7   7
#define GPIOB_PIN8   8
#define GPIOB_PIN9   9
#define GPIOB_PIN10  10
#define GPIOB_PIN11  11
#define GPIOB_PIN12  12
#define GPIOB_PIN13  13
#define GPIOB_PIN14  14
#define GPIOB_PIN15  15

/* Port reset values — GPIO defaults after reset */
#define VAL_GPIOA_CFGLR 0x44444444
#define VAL_GPIOA_CFGHR 0x44444444
#define VAL_GPIOA_OUTDR 0x00000000

#define VAL_GPIOB_CFGLR 0x44444444
#define VAL_GPIOB_CFGHR 0x44444444
#define VAL_GPIOB_OUTDR 0x00000000

#define VAL_GPIOC_CFGLR 0x44444444
#define VAL_GPIOC_CFGHR 0x44444444
#define VAL_GPIOC_OUTDR 0x00000000

#define VAL_GPIOD_CFGLR 0x44444444
#define VAL_GPIOD_CFGHR 0x44444444
#define VAL_GPIOD_OUTDR 0x00000000

#ifdef __cplusplus
extern "C" {
#endif
void boardInit(void);
#ifdef __cplusplus
}
#endif

#endif /* _BOARD_H_ */
