---
title: Personalizar
description: Cómo cambiar las pantallas, los idiomas y las placas de DeskTag en el firmware de código abierto, y cómo añadir otros.
head:
  - tag: title
    content: Personalizar pantallas, idiomas y placas | DeskTag
sidebar:
  order: 4
---

Esta página indica qué archivos cambiar. Todos los pasos están en los archivos README de las carpetas `firmware`, `web` y `mounts`.

## Pantallas

Cada pantalla es un archivo en `firmware/components/tag_screens/include/screens`, con sus textos, colores y cara. Para cambiar una pantalla, edita su archivo. Para añadir una, copia un archivo parecido y ponlo en la lista de `Screens.h`.

Lo que aparece tras un toque, y durante cuánto tiempo, está en `firmware/main/logic/ScreenRules.cpp`.

## Idiomas

Las pantallas están escritas en inglés. Cada uno de los demás idiomas es un archivo con traducciones en `firmware/components/tag_localization/include/languages`. Para añadir un idioma, copia `German.h`. Las pruebas indican los textos sin traducir y los que no caben.

La fuente cubre los idiomas de Europa occidental, pero no tiene letras como č, ć y đ.

## Placas

Cada placa es un archivo en `firmware/main/boards`, con sus pines y controladores. Una placa nueva también necesita el tamaño de su pantalla, ajustes de compilación y un preset. El firmware requiere un ESP32-S3 con 16 MB de flash y 8 MB de PSRAM.

## Soportes

Los soportes para monitor están escritos en Python, con sus medidas en `mounts/src/desktag_mount/mounts.py`. Las pruebas comprueban que la placa y el cable siguen encajando después de un cambio.

## Sitio web y vista previa

Este sitio web está en la carpeta `web`. Tiene su propia copia de las pantallas, así que cámbialas también ahí.
