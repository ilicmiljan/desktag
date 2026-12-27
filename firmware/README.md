# DeskTag firmware

The firmware for the two DeskTag boards, written in C++ with ESP-IDF.

| Name    | Preset    | Board                                                                                         |
| ------- | --------- | --------------------------------------------------------------------------------------------- |
| Waffle  | `waffle`  | [Waveshare ESP32-S3-Touch-AMOLED-1.64](https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-1.64) |
| Pancake | `pancake` | [Waveshare ESP32-S3-Touch-LCD-1.46](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.46)       |

## Build and flash

Install [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/get-started/) 6.1.1 or newer and open its terminal in this folder. Use the preset of your board in these commands:

```sh
idf.py --preset waffle menuconfig     # Change the settings, under DeskTag
idf.py --preset waffle flash monitor  # Build, flash and show the log
```

Waffle V1 and V1.1 are wired differently. The firmware is set up for V1.1, so change **Board revision** in the settings before you flash a V1.

To use CLion, add a toolchain with the name `ESP-IDF` and choose `export.sh` from ESP-IDF as its environment file (`export.bat` on Windows). Then enable the preset of your board.

## Tests

The tests run in Espressif's [emulator](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-guides/tools/qemu.html), which you install separately:

```sh
cd test
idf.py qemu monitor
```

To run them on a board, use `idf.py flash monitor` in the same folder. Flash the firmware again afterwards.

## Release

Push a tag with the version, such as `v1.0.0`. GitHub then builds both boards and publishes a release with one file for each. The file for Waffle is for V1.1.

## Bluetooth

A paired computer can use two characteristics:

- **Request:** Write a message such as `{"screen": "lunch", "values": {"time": "13:30"}}` to change the screen.
- **Visible screen:** Read it or subscribe to it to know what the tag shows. After a tap it is `{"screen": "knocked"}`. To answer, request `coming`, `five` or `sorry`.

The [Bluetooth Docs](../web/src/content/docs/docs/bluetooth.mdx) have the identifiers and everything a message can contain.

## Folders

| Folder        | Content                                                       |
| ------------- | ------------------------------------------------------------- |
| `main/`       | The application: boards, touch, Bluetooth and what a tap does |
| `components/` | The screens, their translations and the drawing               |
| `test/`       | The project that runs all tests                               |

The website has its own copy of the screens and texts, so change them there too.
