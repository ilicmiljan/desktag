# DeskTag website

The landing page, the docs and the preview of DeskTag, in English, German and Spanish. It is built with [Astro](https://astro.build) and [Starlight](https://starlight.astro.build), and uses React for the interactive parts.

## Getting started

You need Node.js. With nvm, `nvm install` picks the version in `.nvmrc`.

```sh
npm install
npm run dev
```

The website is then at http://localhost:5190.

| Command          | What it does                          |
| ---------------- | ------------------------------------- |
| `npm run dev`    | Starts the website with live reload   |
| `npm test`       | Builds the website and runs the tests |
| `npm run build`  | Checks types and builds into `dist`   |
| `npm run lint`   | Checks the code                       |
| `npm run format` | Formats all files                     |

## Folders

| Folder             | Content                                       |
| ------------------ | --------------------------------------------- |
| `src/content/docs` | The docs, in Markdown                         |
| `src/i18n`         | The texts of the other pages and the tags     |
| `src/screens`      | The screens of the tag                        |
| `src/components`   | The parts of the landing page and the preview |
| `src/styles`       | Colors, sizes and basic styles                |

When you change a text or a docs page, change it in every language. The tests find missing texts and pages.

The firmware has its own copy of the screens and their texts, so change them there too.
