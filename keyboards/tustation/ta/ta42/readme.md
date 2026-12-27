# TuStation TA42

A 42-key staggered mechanical keyboard with a CH32F203 microcontroller.

* Keyboard Maintainer: [TuStation Team](https://github.com/tustation)
* Hardware Supported: TA42 PCB, CH32F203
* Hardware Availability: [TuStation Wiki](http://wiki.tustation.cn:100/)

## Features

- 4×12 matrix with a staggered layout and 2.25u and 2.75u thumb keys
- Single-color backlight with breathing and four synchronized indicator LEDs
- Independent Caps Lock indicator by default
- Vial support via the `vial` keymap

In both keymaps, hold the 2.75u key to the right of the spacebar to access the number and backlight layer. On that layer, press Z to dim the backlight, X to toggle breathing, C to toggle the backlight, V to cycle brightness levels, or B to brighten it.

## Bootloader

Hold the top-left key (Esc by default) while plugging in the USB cable to enter the CH32duino bootloader. Bootmagic also resets the saved QMK configuration.

## Making firmware

    make tustation/ta/ta42:default
    make tustation/ta/ta42:vial

Set `TUSTATION_USE_CAPS_LOCK_LED=0` to let the Caps Lock LED follow the backlight.

    make tustation/ta/ta42:vial EXTRAFLAGS=-DTUSTATION_USE_CAPS_LOCK_LED=0

## Flashing

Use the `dfu-util` target to upload firmware through the CH32duino bootloader over USB.

    make tustation/ta/ta42:default:dfu-util
    make tustation/ta/ta42:vial:dfu-util

## QMK Build Environment

See the [QMK setup guide](https://docs.qmk.fm/newbs_getting_started) for instructions on setting up the build environment.
