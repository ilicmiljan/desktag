import { readdirSync, readFileSync } from 'node:fs'
import { describe, expect, it } from 'vitest'

// These tests read the finished pages in `dist`, which `npm test` builds first.

const ORIGIN = 'https://desktag.example'

const PAGES = readdirSync('dist', { recursive: true, encoding: 'utf8' })
  .filter((file) => file.endsWith('index.html'))
  .map((file) => ({
    address: `/${file.replace('index.html', '')}`,
    page: new DOMParser().parseFromString(readFileSync(`dist/${file}`, 'utf8'), 'text/html'),
  }))

const getPage = (address: string) => PAGES.find((candidate) => candidate.address === address)?.page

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
