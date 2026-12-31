# My nice!60 Configuration

This is my personal [ZMK](https://zmk.dev/) setup for my nice!60 keyboard. It connects wirelessly through a USB dongle (`nrf52840_mdk_usb_dongle`) instead of pairing with each computer over Bluetooth.

![nice!60 keyboard with blue and white keycaps next to its white USB dongle](images/keyboard.png)

## What's Customized

- **Caps Lock doubles as Fn:** tap it for Caps Lock, or hold it for the second layer.
- **Navigation and mouse layer:** while holding Fn or Caps Lock, WASD become arrow keys, IJKL move the mouse, and U and O click. The number row becomes F1 to F12, and there are volume and media keys.
- **Automatic reconnection:** the keyboard keeps trying to reach the dongle after losing it, and restarts itself if that doesn't work.
- **Restart shortcut:** Fn+Shift+B restarts the keyboard, even without the dongle.
- **Deep sleep:** the keyboard sleeps after 15 minutes idle to save battery.
- **Longer debounce:** filters out repeated letters from switches that briefly lose contact.

The key layout is in [`config/nice60.keymap`](config/nice60.keymap), and the keyboard's settings are in [`config/nice60.conf`](config/nice60.conf).

## Building Firmware Locally

This project includes a script to build the firmware locally using Docker.

### Prerequisites

- [Docker](https://www.docker.com/)

### Build Instructions

Execute the build script from the repository root:

```bash
./build.sh
```

The script initializes a Zephyr workspace in an isolated `.zmk-cache` directory to prevent cluttering the host system, then compiles the firmware.

### Output Files

Upon completion, the following `.uf2` files are generated in the root directory:

- `keyboard.uf2`: Standard firmware for the nice!60 keyboard.
- `dongle.uf2`: Standard firmware for the dongle.
- `keyboard_settings_reset.uf2`: Clears Bluetooth pairing data on the keyboard.
- `dongle_settings_reset.uf2`: Clears Bluetooth pairing data on the dongle.


## Flashing

1. Double-tap the physical reset button on the device to enter bootloader mode.
2. The device will mount as a USB mass storage drive.
3. Copy the relevant `.uf2` file to the drive. The device will automatically flash the firmware and restart.

## Restarting the Keyboard

Press Fn+Shift+B, then release B. This restarts the keyboard itself, and works even when the dongle isn't connected.
