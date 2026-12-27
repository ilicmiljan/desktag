import { SITE_URL } from '../data/project'

/** What the docs and the other pages both have in their head: icons, and the picture that apps show next to a link. */
export const listSharedHeadTags = (imageDescription: string) =>
  [
    // Google Search and older browsers don't support the SVG icon.
    { tag: 'link', attrs: { rel: 'icon', href: '/favicon.ico', sizes: '32x32' } },
    { tag: 'link', attrs: { rel: 'apple-touch-icon', href: '/apple-touch-icon.png' } },
    { tag: 'meta', attrs: { property: 'og:image', content: `${SITE_URL}/share.png` } },
    { tag: 'meta', attrs: { property: 'og:image:width', content: '1200' } },
    { tag: 'meta', attrs: { property: 'og:image:height', content: '630' } },
    { tag: 'meta', attrs: { property: 'og:image:alt', content: imageDescription } },
  ] as const
