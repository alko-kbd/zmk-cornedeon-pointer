# ZMK Config Cornedeon Pointer with TrackPoint Support

Based on [Example ZMK Config](https://github.com/infused-kim/kb_zmk_ps2_mouse_trackpoint_driver-zmk_config) for [PS/2 Mouse & TrackPoint zmk module.](https://github.com/infused-kim/kb_zmk_ps2_mouse_trackpoint_driver/).

Keyboard Maintainer: [alko](https://github.com/alko-kbd/) [alko@cornedeon.ru](mailto:alko@cornedeon.ru)

Web Site: [cornedeon.ru](https://cornedeon.ru/Cornedeon-Pointer.html)

![Cornedeon Pointer](./img/cornedeon_pointer.jpg)

## Features

- Handwired
- 3D-printed case
- Integrated TrackPoint
- Optional 1.3" on-half OLED display with custom status screen
- Battery 500 mA\*h
- Optional dongle
- Used own fork [PS/2 Mouse & TrackPoint zmk module](https://github.com/alko-kbd/zmk-ps2-mouse-trackpoint-driver)
- Used own fork [Yet another Dongle Screen (YADS)](https://github.com/alko-kbd/zmk-dongle-screen/)

## Build

1. With github actions.
2. With local toolchain, see [ZMK docs](https://zmk.dev/docs/development/local-toolchain/setup).  
   git clone https://github.com/alko-kbd/zmk-cornedeon-pointer.git  
   ./build.sh left|right|right_central|yads
