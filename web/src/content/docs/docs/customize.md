---
title: Customize
description: Where to change the screens, languages and boards of DeskTag in the open source firmware, and how to add your own.
head:
  - tag: title
    content: Customize Screens, Languages and Boards | DeskTag
sidebar:
  order: 3
---

This page shows which files to change. The README files in the `firmware` and `web` folders have every step.

## Screens

Each screen is one file in `firmware/components/tag_screens/include/screens`, with its texts, colors and face. To change a screen, edit its file. To add one, copy a similar file and list it in `Screens.h`.

What a tap shows, and for how long, is in `firmware/main/logic/ScreenRules.cpp`.

## Languages

The screens are written in English. Every other language is one file with translations in `firmware/components/tag_localization/include/languages`. To add a language, copy `German.h`. The tests list texts without a translation and texts that do not fit.

The font covers Western European languages, but has no letters such as č, ć and đ.

## Boards

Each board is one file in `firmware/main/boards`, with its pins and drivers. A new board also needs its panel size, build settings and a preset. The firmware expects an ESP32-S3 with 16 MB of flash and 8 MB of PSRAM.

## Website and preview

This website is in the `web` folder. It has its own copy of the screens, so change them there too.
