import { readdirSync, readFileSync } from 'node:fs'
import { describe, expect, it } from 'vitest'

const FOLDER = 'src/content/docs'
const ENGLISH_PAGES = readdirSync(`${FOLDER}/docs`)

/** The place in the menu, headings, tables, code blocks and components of a page, in order. */
const outlineOf = (page: string) => page.match(/^( +order: \d+|#+(?= )|\||```.*|<\/?\w+)/gm)

/** Commands, names in code and addresses. They are the same in every language. */
const listCode = (page: string) => page.match(/```[^]*?```|`[^`]+`|\]\(.+?\)/g)?.toSorted()

const read = (path: string) => readFileSync(`${FOLDER}/${path}`, 'utf8')

describe.each([
  { name: 'German', folder: 'de/docs' },
  { name: 'Spanish', folder: 'es/docs' },
])('the $name docs', ({ folder }) => {
  it('have the same pages as the English docs', () => {
    expect(readdirSync(`${FOLDER}/${folder}`)).toEqual(ENGLISH_PAGES)
  })

  it.each(ENGLISH_PAGES)('have the outline and the code of the English %s', (file) => {
    const translation = read(`${folder}/${file}`)
    const original = read(`docs/${file}`)

    expect(outlineOf(translation)).toEqual(outlineOf(original))
    expect(listCode(translation)).toEqual(listCode(original))
  })
})
