# TuStation TQ64

A 64-key ANSI mechanical keyboard with an STM32F103RCT6 microcontroller.

* Keyboard Maintainer: [TuStation Team](https://github.com/tustation)
* Hardware Supported: TQ64 PCB, STM32F103RCT6
* Hardware Availability: [TuStation Wiki](http://wiki.tustation.cn:100/)

## Features

- 64-key ANSI layout with dedicated arrow keys and an Insert key
- 5×14 matrix
- STM32F103RCT6 MCU, stm32duino bootloader
- Single-color backlight with four synchronized indicator LEDs
- Independent Caps Lock indicator by default
- Vial-compatible via vial keymap
- QMK extrakey, mousekey, NKRO supported

Hold Fn immediately to the right of the spacebar to access F1 through F12 on the number row.

While holding Fn, press Z to dim the backlight, X to toggle breathing, C to toggle the backlight, V to cycle brightness levels, or B to brighten it.

To unlock Vial, hold Esc and Backspace when prompted.

## Bootloader

Enter the bootloader in any of the following ways:

* **Bootmagic reset**: Hold down the top-left key while plugging in the USB
* **Physical reset button**: Short press the RST button on the PCB

## Making firmware

    make tustation/tq/tq64:default
    make tustation/tq/tq64:vial

By default, `TUSTATION_USE_CAPS_LOCK_LED=1` uses TIM3 CH2 on PB5 for the independent Caps Lock indicator. Set it to `0` to use the same PWM channel as a sixth backlight channel.

    make tustation/tq/tq64:vial EXTRAFLAGS=-DTUSTATION_USE_CAPS_LOCK_LED=0

## Flashing

    make tustation/tq/tq64:default:flash
    make tustation/tq/tq64:vial:flash

## QMK Build Environment

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).
