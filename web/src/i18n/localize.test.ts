import { expect, it } from 'vitest'
import { localize } from './localize'

const PAGES = [
  { currentLocale: 'en', path: '/docs/bluetooth/' },
  { currentLocale: 'de', path: '/de/docs/bluetooth/' },
  { currentLocale: 'es', path: '/es/docs/bluetooth/' },
]

it.each(PAGES)('links from $path to the same page in every language', ({ currentLocale, path }) => {
  const { linkToLanguage } = localize({ currentLocale, url: new URL(path, 'https://example.com') })

  expect([linkToLanguage('en'), linkToLanguage('de'), linkToLanguage('es')]).toEqual(PAGES.map((page) => page.path))
})

it.each(PAGES)('links to pages in the same language, such as $path', ({ currentLocale, path }) => {
  const { linkTo } = localize({ currentLocale, url: new URL('https://example.com') })

  expect(linkTo('docs/bluetooth')).toBe(path)
})
