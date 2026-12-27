import { existsSync, readdirSync, readFileSync } from 'node:fs'
import { describe, expect, it } from 'vitest'
import { ALLOW_INDEXING, CONTACT_EMAIL, REPOSITORY_URL, SITE_URL } from './data/project'

// These tests read the finished pages in `dist`, which `npm test` builds first.

const ORIGIN = 'https://desktag.example'

const PAGES = readdirSync('dist', { recursive: true, encoding: 'utf8' })
  .filter((file) => file.endsWith('.html'))
  .map((file) => ({
    address: `/${file.replace('index.html', '')}`,
    page: new DOMParser().parseFromString(readFileSync(`dist/${file}`, 'utf8'), 'text/html'),
  }))

/** All except the page for wrong addresses. */
const CONTENT_PAGES = PAGES.filter(({ address }) => address !== '/404.html')

/** Words that stay lowercase in the middle of a title. */
const SMALL_WORDS = /^(an?|and|for|of|the|der|den|für|per|und)$/

const getPage = (address: string) => PAGES.find((candidate) => candidate.address === address)?.page

const getMeta = (page: Document, name: string) =>
  page.querySelector(`meta[name='${name}'], meta[property='${name}']`)?.getAttribute('content') ?? ''

/** The links of a page to this website, with the language that each should lead to. */
const listOwnLinks = (address: string, page: Document) =>
  [...page.querySelectorAll('a')]
    .map((link) => ({
      url: new URL(link.getAttribute('href') ?? '', ORIGIN + address),
      language: link.getAttribute('hreflang') ?? page.documentElement.lang,
    }))
    .filter(({ url }) => url.origin === ORIGIN)

function exists({ pathname, hash }: URL) {
  const page = getPage(pathname)
  return page && (hash === '' || page.getElementById(decodeURIComponent(hash.slice(1))))
}

describe.each(PAGES)('[Integration] $address', ({ address, page }) => {
  const links = listOwnLinks(address, page)

  it('has no broken links', () => {
    const brokenLinks = links.filter(({ url }) => !exists(url))

    expect(brokenLinks.map(({ url }) => url.href)).toEqual([])
  })

  it.each(['vercel-analytics', 'vercel-speed-insights'])('has %s once, so that its visits are counted once', (name) => {
    expect(page.querySelectorAll(name)).toHaveLength(1)
  })

  // The preview gets its link in the browser. Its own test covers that.
  it.skipIf(address.endsWith('/preview/'))('leads to the privacy page, because it counts visits', () => {
    expect(links.map(({ url }) => url.pathname)).toContainEqual(expect.stringMatching(/\/privacy\/$/))
  })

  it('leads to another language only where you pick one', () => {
    const wrongLinks = links.filter(({ url, language }) => getPage(url.pathname)?.documentElement.lang !== language)

    expect(wrongLinks.map(({ url }) => url.href)).toEqual([])
  })

  it('has a menu for every button that opens one', () => {
    const menuIds = [...page.querySelectorAll('[popovertarget]')].map((button) => button.getAttribute('popovertarget'))

    expect(menuIds.filter((id) => !page.querySelector(`#${id}[popover]`))).toEqual([])
  })

  it('uses every id once, so that links to it lead to the right place', () => {
    const ids = [...page.querySelectorAll('body [id]')].map(({ id }) => id)

    expect(ids.filter((id, index) => ids.indexOf(id) !== index)).toEqual([])
  })

  it('has a title that starts or ends with the name', () => {
    expect(page.title).toMatch(/^DeskTag: | \| DeskTag$/)
  })

  // Spanish titles have a capital letter only in the first word and in names.
  it.skipIf(page.documentElement.lang === 'es')('has a title in title case', () => {
    const lowercaseWords = page.title.split(' ').filter((word) => /^\p{Ll}/u.test(word) && !SMALL_WORDS.test(word))

    expect(lowercaseWords).toEqual([])
  })

  it('has the files of its icons and of the picture for shared links', () => {
    const icons = [...page.querySelectorAll('link[rel~="icon"], link[rel="apple-touch-icon"]')]
    const files = [...icons.map((icon) => icon.getAttribute('href')), getMeta(page, 'og:image').replace(SITE_URL, '')]

    expect(files).toHaveLength(4)
    expect(files.filter((file) => !file || !existsSync(`dist${file}`))).toEqual([])
  })

  it('opens GitHub in a new tab', () => {
    const targets = [...page.querySelectorAll(`a[href="${REPOSITORY_URL}"]`)].map((link) => link.getAttribute('target'))

    expect(new Set(targets)).toEqual(new Set(['_blank']))
  })

  it('has the picture for shared links in its language', () => {
    expect(getMeta(page, 'og:image')).toBe(`${SITE_URL}/share-${page.documentElement.lang}.png`)
  })
})

/** The addresses in a sitemap. */
const listAddresses = (xml: string) => [...xml.matchAll(/<loc>(.*?)<\/loc>/g)].map(([, address]) => address)

describe('[Integration] search engines', () => {
  it('find the list of pages through robots.txt', () => {
    const robots = readFileSync('dist/robots.txt', 'utf8')
    const [pageList] = listAddresses(readFileSync('dist/sitemap-index.xml', 'utf8'))

    expect(robots).toContain(`Sitemap: ${SITE_URL}/sitemap-index.xml`)
    expect(pageList).toBe(`${SITE_URL}/sitemap-0.xml`)
  })

  it('get the same address for a page from the list and from the page itself', () => {
    const ownAddresses = CONTENT_PAGES.map(({ page }) =>
      page.querySelector('link[rel="canonical"]')?.getAttribute('href'),
    )

    expect(new Set(listAddresses(readFileSync('dist/sitemap-0.xml', 'utf8')))).toEqual(new Set(ownAddresses))
  })

  it.each(['title', 'description'])('get a different %s for every page', (name) => {
    const texts = CONTENT_PAGES.map(({ page }) => (name === 'title' ? page.title : getMeta(page, name)))

    expect(texts).not.toContain('')
    expect(new Set(texts).size).toBe(CONTENT_PAGES.length)
  })

  it('get the name of the website from the start page', () => {
    const data = getPage('/')?.querySelector('script[type="application/ld+json"]')?.textContent ?? '{}'

    expect(JSON.parse(data)).toMatchObject({ '@type': 'WebSite', name: 'DeskTag', url: `${SITE_URL}/` })
  })

  it('leave out every page while indexing is not allowed', () => {
    const indexedPages = CONTENT_PAGES.filter(({ page }) => getMeta(page, 'robots') !== 'noindex')

    expect(indexedPages).toHaveLength(ALLOW_INDEXING ? CONTENT_PAGES.length : 0)
  })

  it('leave out the page for wrong addresses', () => {
    const page = getPage('/404.html')

    expect(page && getMeta(page, 'robots')).toBe('noindex')
    expect(page?.querySelector('link[rel="canonical"], link[rel="alternate"]')).toBeNull()
  })
})

it.each(['/docs/', '/de/docs/', '/es/docs/'])(
  '[Integration] the menu and the footer of %s list the same docs',
  (address) => {
    const listDocs = (container: string) =>
      [...(getPage(address)?.querySelectorAll(`${container} a[href*="/docs/"]`) ?? [])].map((link) =>
        link.textContent.trim(),
      )

    expect(listDocs('footer nav')).toEqual(listDocs('nav.sidebar'))
  },
)

it.each(['/privacy/', '/de/privacy/', '/es/privacy/'])(
  '[Integration] %s shows the email address to people, but not to bots that search the HTML',
  (address) => {
    const html = readFileSync(`dist${address}index.html`, 'utf8')
    const link = getPage(address)?.querySelector('a[href^="mailto:"]')

    expect(link?.textContent).toBe(CONTACT_EMAIL)
    expect(link?.getAttribute('href')).toBe(`mailto:${CONTACT_EMAIL}`)
    expect(html).not.toContain(CONTACT_EMAIL)
    expect(html).not.toContain('mailto:')
  },
)
