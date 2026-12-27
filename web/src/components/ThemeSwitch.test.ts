import { resolve } from 'node:path'
import { Browser } from 'happy-dom'
import { expect, it } from 'vitest'

type Theme = 'light' | 'dark'

const ORIGIN = 'https://desktag.example'

/** Opens a finished page from `dist`, which `npm test` builds first, and runs its scripts. */
async function visit(systemTheme: Theme) {
  const browser = new Browser({
    settings: {
      device: { prefersColorScheme: systemTheme },
      enableJavaScriptEvaluation: true,
      fetch: { virtualServers: [{ url: ORIGIN, directory: resolve('dist') }] },
      handleDisabledFileLoadingAsSuccess: true,
      // The scripts are our own.
      suppressInsecureJavaScriptEnvironmentWarning: true,
    },
  })
  const tab = browser.newPage()
  await tab.goto(`${ORIGIN}/docs/`)
  await tab.waitUntilComplete()
  const { window } = tab.mainFrame
  const { document } = window

  return {
    getTheme: () => document.documentElement.dataset.theme,
    switchTheme: () => document.getElementById('theme-switch')?.dispatchEvent(new window.Event('click')),
    /** Goes back to the page after the system changed its theme. The browser shows it as it was. */
    returnWith: (newSystemTheme: Theme) => {
      browser.settings.device.prefersColorScheme = newSystemTheme
      window.dispatchEvent(new window.Event('pageshow'))
    },
  }
}

it('[Integration] follows the system', async () => {
  const { getTheme, returnWith } = await visit('dark')
  expect(getTheme()).toBe('dark')

  returnWith('light')

  expect(getTheme()).toBe('light')
})

it('[Integration] keeps the theme you switch to', async () => {
  const { getTheme, switchTheme, returnWith } = await visit('light')

  switchTheme()
  expect(getTheme()).toBe('dark')

  returnWith('light')
  expect(getTheme()).toBe('dark')
})

it('[Integration] follows the system again when you switch back to its theme', async () => {
  const { getTheme, switchTheme, returnWith } = await visit('light')
  switchTheme()
  switchTheme()

  returnWith('dark')

  expect(getTheme()).toBe('dark')
})
