import type { AstroGlobal } from 'astro'
import { getRelativeLocaleUrl } from 'astro:i18n'
import { LANGUAGES, type LanguageId } from './languages'
import { TEXTS } from './texts'

/** What a page needs in its own language, which Astro knows from its address. */
export function localize({ currentLocale, url }: Pick<AstroGlobal, 'currentLocale' | 'url'>) {
  const language = LANGUAGES.find(({ lang }) => lang === currentLocale)
  if (!language) throw new Error(`Unknown language: ${currentLocale}`)

  const linkTo = (path: string) => getRelativeLocaleUrl(language.lang, path)
  const currentPath = url.pathname.replace(linkTo(''), '')

  return {
    language,
    texts: TEXTS[language.lang],
    /** The address of a page in the same language. */
    linkTo,
    /** The address of the current page in another language. */
    linkToLanguage: (lang: LanguageId) => getRelativeLocaleUrl(lang, currentPath),
  }
}
