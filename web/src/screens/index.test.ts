import { expect, it } from 'vitest'
import { TEXTS } from '../i18n/texts'
import { SCREENS } from './index'

it('the gallery shows every screen that has texts, once', () => {
  const ids = SCREENS.map(({ id }) => id)

  expect(ids.toSorted()).toEqual(Object.keys(TEXTS.en.screens).toSorted())
})
