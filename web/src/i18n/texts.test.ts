import { expect, it } from 'vitest'
import { TEXTS } from './texts'

type TextTree = { [key: string]: string | TextTree }

/** The {{placeholders}} of a text. Their order can change in a translation. */
const listPlaceholders = (text: string) => (text.match(/\{\{\w+\}\}/g) ?? []).toSorted()

/** The same tree, with only the placeholders of each text. */
const placeholdersOf = (texts: TextTree): object =>
  Object.fromEntries(
    Object.entries(texts).map(([key, value]) => [
      key,
      typeof value === 'string' ? listPlaceholders(value) : placeholdersOf(value),
    ]),
  )

const { en, ...translations } = TEXTS

it.each(Object.entries(translations))(
  'the "%s" texts have the keys and placeholders of the English texts',
  (_, texts) => {
    expect(placeholdersOf(texts)).toEqual(placeholdersOf(en))
  },
)
