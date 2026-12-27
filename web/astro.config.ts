import react from '@astrojs/react'
import starlight from '@astrojs/starlight'
import { defineConfig } from 'astro/config'
import { SITE_URL } from './src/data/project.ts'
import { LOCALES } from './src/i18n/languages.ts'
import { TEXTS } from './src/i18n/texts.ts'

export default defineConfig({
  site: SITE_URL,
  trailingSlash: 'always',
  server: { port: 5190 },
  integrations: [
    react(),
    starlight({
      title: { en: 'DeskTag docs', de: 'DeskTag-Doku', es: 'Documentación de DeskTag' },
      locales: LOCALES,
      sidebar: [
        { autogenerate: { directory: 'docs' } },
        {
          label: TEXTS.en.navigation.preview,
          translations: { de: TEXTS.de.navigation.preview, es: TEXTS.es.navigation.preview },
          link: '/preview/',
        },
      ],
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
