import { act, fireEvent, render, screen, within } from '@testing-library/react'
import userEvent from '@testing-library/user-event'
import { afterEach, describe, expect, it, vi } from 'vitest'
import { TEXTS } from '../../i18n/texts'
import { readAloud, type ScreenId } from '../../screens/screen'
import { PreviewPage } from './PreviewPage'

const { screens } = TEXTS.en

const textOf = (id: ScreenId) => readAloud(screens[id])
const getButton = (name: string | RegExp) => screen.getByRole('button', { name })
const isChosen = (name: string | RegExp) => getButton(name).getAttribute('aria-pressed') === 'true'
const getTag = () => getButton(/tap to see how it responds/)
const getCard = (id: ScreenId) => getButton(textOf(id))
const getCards = () => screen.getAllByRole('listitem').map((item) => within(item).getByRole('button'))
const getReply = (id: ScreenId) => getButton(screens[id].headline)

/** The page announces what the tag shows to screen readers. */
const getAnnouncement = () => screen.getByRole('status').textContent

const openPreview = () => {
  render(<PreviewPage texts={TEXTS.en} privacyLink={{ name: 'Privacy', href: '/privacy/' }} />)
  return userEvent.setup()
}

afterEach(() => {
  vi.useRealTimers()
})

describe('[Integration] preview', () => {
  it('leads to the privacy page', () => {
    openPreview()

    expect(screen.getByRole('link', { name: 'Privacy' }).getAttribute('href')).toBe('/privacy/')
  })

  it('shows the screen you pick on the tag', async () => {
    const user = openPreview()

    await user.click(getCard('lunch'))

    expect(getAnnouncement()).toContain(textOf('lunch'))
  })

  describe('tapping the tag', () => {
    it('asks you for a reply when you are at your desk, and shows it', async () => {
      const user = openPreview()

      await user.click(getTag())
      expect(getAnnouncement()).toContain(textOf('knocked'))

      await user.click(getReply('coming'))
      expect(getAnnouncement()).toContain(textOf('coming'))
    })

    it('says who to ask when you are away, without asking you', async () => {
      const user = openPreview()
      await user.click(getCard('lunch'))

      await user.click(getTag())

      expect(getAnnouncement()).toContain(textOf('urgentSoon'))
      expect(screen.queryByRole('button', { name: 'Ignore' })).toBeNull()
    })

    it('shows your status again when you ignore it', async () => {
      const user = openPreview()
      await user.click(getCard('busy'))

      await user.click(getTag())
      await user.click(getButton('Ignore'))

      expect(getAnnouncement()).toContain(textOf('busy'))
    })

    it('does nothing while a response is showing', async () => {
      const user = openPreview()
      const tag = getTag()
      await user.click(tag)
      await user.click(getReply('coming'))

      await user.click(tag)

      expect(getAnnouncement()).toContain(textOf('coming'))
      expect(tag.getAttribute('aria-disabled')).toBe('true')
      expect(screen.getByText(TEXTS.en.preview.hints.responding)).toBeTruthy()
    })

    it('returns keyboard focus to the tag after a reply', async () => {
      const user = openPreview()
      const tag = getTag()
      await user.click(tag)

      getReply('coming').focus()
      await user.keyboard('{Enter}')

      expect(document.activeElement).toBe(tag)
    })

    it('returns keyboard focus to the tag when you do not reply', async () => {
      vi.useFakeTimers({ shouldAdvanceTime: true })
      const user = openPreview()
      const tag = getTag()
      await user.click(tag)
      getReply('coming').focus()

      act(() => {
        vi.advanceTimersByTime(60_000)
      })

      expect(document.activeElement).toBe(tag)
    })

    it('leaves keyboard focus alone when the prompt did not have it', async () => {
      const user = openPreview()
      await user.click(getTag())
      await user.click(document.body)

      await user.keyboard('{ArrowRight}')

      expect(document.activeElement).toBe(document.body)
    })
  })

  describe('picking a card during a response', () => {
    it('shows another screen at once', async () => {
      const user = openPreview()
      await user.click(getTag())

      await user.click(getCard('lunch'))

      expect(getAnnouncement()).toContain(textOf('lunch'))
    })

    it('shows the selected status again', async () => {
      const user = openPreview()
      await user.click(getTag())

      await user.click(getCard('free'))

      expect(getAnnouncement()).toContain(textOf('free'))
    })
  })

  describe('the settings', () => {
    it('change to what you choose', async () => {
      const user = openPreview()

      await user.click(getButton('Sideways'))
      await user.click(getButton('Face only'))
      fireEvent.change(screen.getByRole('slider'), { target: { value: '10' } })

      expect(isChosen('Sideways')).toBe(true)
      expect(isChosen('Face only')).toBe(true)
      expect(screen.getByText('10 fps')).toBeTruthy()
    })

    it('offer an orientation only for the board that is not round', async () => {
      const user = openPreview()
      expect(screen.queryByRole('group', { name: 'Orientation' })).toBeTruthy()

      await user.click(getButton(/^Pancake/))

      expect(isChosen(/^Pancake/)).toBe(true)
      expect(screen.queryByRole('group', { name: 'Orientation' })).toBeNull()
    })
  })

  describe('arrow keys', () => {
    it('leave the shortcuts of the browser alone', async () => {
      const user = openPreview()

      await user.keyboard('{Alt>}{ArrowRight}{/Alt}')

      expect(getAnnouncement()).toContain(textOf('free'))
    })

    it('go through the cards in the order of the page', async () => {
      const user = openPreview()
      const cards = getCards()
      await user.click(cards[0])

      for (const card of cards) {
        expect(card.getAttribute('aria-pressed')).toBe('true')
        await user.keyboard('{ArrowRight}')
      }
    })

    it('go around at both ends', async () => {
      const user = openPreview()
      const cards = getCards()
      await user.click(cards[0])

      await user.keyboard('{ArrowLeft}')
      expect(cards[cards.length - 1].getAttribute('aria-pressed')).toBe('true')

      await user.keyboard('{ArrowRight}')
      expect(cards[0].getAttribute('aria-pressed')).toBe('true')
    })

    it('move keyboard focus along with the selected card', async () => {
      const user = openPreview()
      const [firstCard, secondCard] = getCards()
      await user.click(firstCard)

      await user.keyboard('{ArrowRight}')

      expect(document.activeElement).toBe(secondCard)
    })

    it('leave the screen alone while you use the frame rate slider', async () => {
      const user = openPreview()
      screen.getByRole('slider', { name: 'Frames per second' }).focus()

      await user.keyboard('{ArrowRight}')

      expect(getAnnouncement()).toContain(textOf('free'))
    })

    it('leave the screen alone while you choose a reply', async () => {
      const user = openPreview()
      await user.click(getTag())
      getReply('coming').focus()

      await user.keyboard('{ArrowRight}')

      expect(getAnnouncement()).toContain(textOf('knocked'))
    })
  })
})
