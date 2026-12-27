import { render, screen } from '@testing-library/react'
import userEvent from '@testing-library/user-event'
import { expect, it, vi } from 'vitest'
import { BOARDS } from '../../data/boards'
import { TEXTS } from '../../i18n/texts'
import { readAloud } from '../../screens/screen'
import { Hero } from './Hero'

const { landing, screens } = TEXTS.en

it('[Integration] shows the status you pick on both boards', async () => {
  // The browser that the tests run in has no layout, and the tags only appear where they have space.
  vi.spyOn(HTMLElement.prototype, 'clientWidth', 'get').mockReturnValue(500)
  const user = userEvent.setup()
  render(<Hero texts={landing.hero} screens={screens} previewHref="/preview/" customizeHref="/docs/customize/" />)

  await user.click(screen.getByRole('button', { name: screens.busy.headline }))

  expect(screen.getAllByRole('img', { name: readAloud(screens.busy) })).toHaveLength(BOARDS.length)
})
