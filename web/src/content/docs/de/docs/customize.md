---
title: Anpassen
description: So änderst du die Anzeigen, Sprachen und Boards von DeskTag in der Open-Source-Firmware und fügst eigene hinzu.
head:
  - tag: title
    content: Anpassen der Anzeigen, Sprachen und Boards | DeskTag
sidebar:
  order: 4
---

Diese Seite zeigt, welche Dateien du änderst. Alle Schritte stehen in den README-Dateien der Ordner `firmware`, `web` und `mounts`.

## Anzeigen

Jede Anzeige ist eine Datei in `firmware/components/tag_screens/include/screens`, mit Texten, Farben und Gesicht. Um eine Anzeige zu ändern, bearbeite ihre Datei. Für eine neue kopiere eine ähnliche Datei und trage sie in `Screens.h` ein.

Was nach dem Antippen erscheint und wie lange, steht in `firmware/main/logic/ScreenRules.cpp`.

## Sprachen

Die Anzeigen sind auf Englisch geschrieben. Jede weitere Sprache ist eine Datei mit Übersetzungen in `firmware/components/tag_localization/include/languages`. Für eine neue Sprache kopiere `German.h`. Die Tests nennen Texte, die nicht übersetzt oder zu lang sind.

Die Schrift deckt westeuropäische Sprachen ab, hat aber keine Buchstaben wie č, ć und đ.

## Boards

Jedes Board ist eine Datei in `firmware/main/boards`, mit Pins und Treibern. Ein neues Board braucht außerdem seine Displaygröße, Build-Einstellungen und ein Preset. Die Firmware setzt einen ESP32-S3 mit 16 MB Flash und 8 MB PSRAM voraus.

## Halterungen

Die Monitorhalterungen sind in Python geschrieben, ihre Maße stehen in `mounts/src/desktag_mount/mounts.py`. Die Tests prüfen, ob Board und Kabel nach einer Änderung noch passen.

## Website und Vorschau

Diese Website liegt im Ordner `web`. Sie hat eine eigene Kopie der Anzeigen, ändere sie also auch dort.
