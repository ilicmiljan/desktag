import de from './de.json'
import en from './en.json'
import es from './es.json'
import type { LanguageId } from './languages'

export type Texts = typeof en

/** What the preview page uses. */
export type PreviewTexts = Pick<Texts, 'preview' | 'sections' | 'boards' | 'screens'>

export const TEXTS: Record<LanguageId, Texts> = { en, de, es }

/** Replaces the {{placeholders}} in a text. */
export const fill = (text: string, values: Record<string, string | number>) =>
  text.replace(/\{\{(\w+)\}\}/g, (_, name: string) => {
    if (!(name in values)) throw new Error(`No value for {{${name}}} in "${text}"`)
    return String(values[name])
  })
