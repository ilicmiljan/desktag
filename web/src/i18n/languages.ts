/** In the form that Starlight expects. The pages of `root` are at the top of the website, the others in a folder. */
export const LOCALES = {
  root: { lang: 'en', label: 'English' },
  de: { lang: 'de', label: 'Deutsch' },
  es: { lang: 'es', label: 'Español' },
} as const

export const LANGUAGES = Object.values(LOCALES)
export type LanguageId = (typeof LANGUAGES)[number]['lang']

/** Lets one file in `src/pages` create a page for each language. */
export const getLanguagePaths = () =>
  Object.keys(LOCALES).map((folder) => ({ params: { language: folder === 'root' ? undefined : folder } }))
