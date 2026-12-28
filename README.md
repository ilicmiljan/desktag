# DeskTag

DeskTag is a small open source display for your desk that shows colleagues whether you are free to talk. It runs on a ready-made ESP32-S3 board with a touch screen.

![Four tags that show the statuses Free, Lunch, Busy and OOTO](.github/assets/tags.png)

It has 13 statuses in four colors. Green means that you are free, amber that you are back soon or only have a moment, red that you can't talk right now, and violet that you are not here today. Your computer sets the status over Bluetooth.

Colleagues can tap the tag to get your attention. If you are at your desk, your computer is notified and can send a reply such as "5 minutes" to the tag. If you are away, the tag says who to ask instead.

## Boards

| Name    | Board                                                                                                    | Screen                   |
| ------- | -------------------------------------------------------------------------------------------------------- | ------------------------ |
| Waffle  | [Waveshare ESP32-S3-Touch-AMOLED-1.64](https://www.waveshare.com/product/esp32-s3-touch-amoled-1.64.htm) | 1.64″ AMOLED, 280×456    |
| Pancake | [Waveshare ESP32-S3-Touch-LCD-1.46](https://www.waveshare.com/esp32-s3-touch-lcd-1.46b.htm)              | 1.46″ round LCD, 412×412 |

The page of Pancake sells several versions. Choose the one with protective cover glass.

To put a Waffle on your monitor, 3D-print one of the [mounts](mounts/README.md).

## Build one

1. Install [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/get-started/) 6.1.1 or newer.
2. Download this repository, connect the board over USB-C and open the ESP-IDF terminal in the `firmware` folder.
3. If you have a Waffle, look for the revision printed on the board. V1 and V1.1 are wired differently, and the firmware is set up for V1.1. For a V1, change **DeskTag > Board revision** in the settings first:

   ```sh
   idf.py --preset waffle menuconfig
   ```

4. Build and flash the firmware. For Pancake, use `--preset pancake`.

   ```sh
   idf.py --preset waffle flash monitor
   ```

The settings also include the language, the look and the brightness. Flash the board again after you change them.

## Set your status

Pair your computer with **DeskTag** and write a JSON message to its Request characteristic. This one shows "Lunch" with "Back at 13:30":

```json
{ "screen": "lunch", "values": { "time": "13:30" } }
```

The [firmware README](firmware/README.md#bluetooth) describes the messages and how to reply to a tap.

## Preview

The website shows every screen on both boards, and lets you tap the tag to see how it responds. To run it, you need Node.js 22.23.4 or newer:

```sh
cd web
npm install
npm run dev
```

The preview is then at http://localhost:5190/preview/.

## Contributing

Issues and pull requests are welcome, whether for a new screen, a language, another board or a fix. The README in each folder explains how to make changes and run the tests.

| Folder                            | Content                                                           |
| --------------------------------- | ----------------------------------------------------------------- |
| [`firmware/`](firmware/README.md) | The firmware, written in C++ with ESP-IDF                         |
| [`web/`](web/README.md)           | The website with the docs and the preview, built with Astro       |
| [`mounts/`](mounts/README.md)     | The 3D-printable monitor mounts, written in Python with build123d |

The firmware and the website each have their own copy of the screens, so change a screen in both.

## License

DeskTag is under the [MIT license](LICENSE). The fonts, Fredoka and Hanken Grotesk, are under the [SIL Open Font License](https://openfontlicense.org).
