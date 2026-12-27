import { readdirSync, readFileSync } from 'node:fs'
import { describe, expect, it } from 'vitest'

const DOCS = 'src/content/docs'
const ENGLISH_PAGES = readdirSync(`${DOCS}/docs`)

/** The place in the menu, headings, lists, tables, code blocks and components of a page, in order. */
const outlineOf = (page: string) => page.match(/^( +order: \d+|#+(?= )|-(?= )|\||```.*|<\/?\w+)/gm)

/** Commands, names in code and addresses. They are the same in every language. */
const listCode = (page: string) => page.match(/```[^]*?```|`[^`]+`|\]\(.+?\)/g)?.toSorted()

const read = (path: string) => readFileSync(`src/content/${path}`, 'utf8')

function expectSameContent(translationPath: string, originalPath: string) {
  const translation = read(translationPath)
  const original = read(originalPath)

  expect(outlineOf(translation)).toEqual(outlineOf(original))
  expect(listCode(translation)).toEqual(listCode(original))
}

describe.each([
  { name: 'German', folder: 'de/docs' },
  { name: 'Spanish', folder: 'es/docs' },
])('the $name docs', ({ folder }) => {
  it('have the same pages as the English docs', () => {
    expect(readdirSync(`${DOCS}/${folder}`)).toEqual(ENGLISH_PAGES)
  })

  it.each(ENGLISH_PAGES)('have the outline and the code of the English %s', (file) => {
    expectSameContent(`docs/${folder}/${file}`, `docs/docs/${file}`)
  })
})

it.each(['de', 'es'])('the privacy page in "%s" has the outline and the links of the English one', (language) => {
  expectSameContent(`privacy/${language}.mdx`, 'privacy/en.mdx')
})
