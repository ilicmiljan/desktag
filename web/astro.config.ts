import react from '@astrojs/react'
import starlight from '@astrojs/starlight'
import { defineConfig } from 'astro/config'
import { SITE_URL } from './src/data/project.ts'
import { LOCALES } from './src/i18n/languages.ts'
import { TEXTS, type Texts } from './src/i18n/texts.ts'

/** A label in the menu of the docs, in every language. */
const menuLabel = (getText: (texts: Texts) => string) => ({
  label: getText(TEXTS.en),
  translations: { de: getText(TEXTS.de), es: getText(TEXTS.es) },
})

export default defineConfig({
  site: SITE_URL,
  trailingSlash: 'always',
  server: { port: 5190 },
  integrations: [
    react(),
    starlight({
      title: 'DeskTag',
      locales: LOCALES,
      sidebar: [
        { ...menuLabel((texts) => texts.docs.menu.build), items: ['docs', 'docs/mount'] },
        { ...menuLabel((texts) => texts.docs.menu.develop), items: ['docs/bluetooth', 'docs/customize'] },
        { ...menuLabel((texts) => texts.navigation.preview), link: '/preview/' },
      ],
      routeMiddleware: './src/routeData.ts',
      customCss: ['./src/styles/starlight.css'],
      components: {
        Header: './src/components/HeaderBar.astro',
        MobileMenuFooter: './src/components/starlight/MobileMenuFooter.astro',
        PageFrame: './src/components/starlight/PageFrame.astro',
        ThemeProvider: './src/components/ThemeProvider.astro',
      },
      expressiveCode: {
        themes: ['starlight-dark'],
        defaultProps: { frame: 'none' },
        styleOverrides: {
          borderRadius: 'var(--radius)',
          borderWidth: '0',
          codeBackground: 'var(--code)',
          codeForeground: 'var(--code-text)',
          frames: { frameBoxShadowCssValue: 'var(--shadow)' },
        },
      },
      // Too few pages to search or to need a table of contents.
      pagefind: false,
      tableOfContents: false,
      disable404Route: true,
    }),
  ],
})
