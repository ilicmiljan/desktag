import { ALLOW_INDEXING, SITE_URL } from '../data/project'
import type { LanguageId } from '../i18n/languages'
import { TEXTS } from '../i18n/texts'

const NOINDEX = { tag: 'meta', attrs: { name: 'robots', content: 'noindex' } } as const

/** What the docs and the other pages both have in their head. */
export const listSharedHeadTags = (lang: LanguageId, allowIndexing = true) =>
  [
    // Google Search and older browsers don't support the SVG icon.
    { tag: 'link', attrs: { rel: 'icon', href: '/favicon.ico', sizes: '32x32' } },
    { tag: 'link', attrs: { rel: 'apple-touch-icon', href: '/apple-touch-icon.png' } },
    { tag: 'meta', attrs: { property: 'og:image', content: `${SITE_URL}/share-${lang}.png` } },
    { tag: 'meta', attrs: { property: 'og:image:width', content: '1200' } },
    { tag: 'meta', attrs: { property: 'og:image:height', content: '630' } },
    { tag: 'meta', attrs: { property: 'og:image:alt', content: TEXTS[lang].shareImage } },
    ...(ALLOW_INDEXING && allowIndexing ? [] : [NOINDEX]),
  ] as const
