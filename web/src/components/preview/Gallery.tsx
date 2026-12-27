import { useRef } from 'react'
import { getBoard, panelSize } from '../../data/boards'
import { useElementSize } from '../../hooks/useElementSize'
import type { PreviewTexts } from '../../i18n/texts'
import { SCREENS, SECTIONS } from '../../screens'
import type { ScreenId } from '../../screens/screen'
import styles from './Gallery.module.css'
import { ScreenCard } from './ScreenCard'
import { useArrowKeys } from './useArrowKeys'
import type { ViewSettings } from './useViewSettings'

/** Seconds between the animations of two cards, so they don't all move together. */
const TIME_OFFSET = 1.7

const CARD_GAP = 20
const MIN_COLUMNS = 2

/** Fills the row with as many cards as fit. Tall panels get narrower cards. */
function fitCards(availableWidth: number, view: ViewSettings) {
  const { width, height } = panelSize(getBoard(view.board), view.upright)
  const minWidth = height / width > 1.4 ? 148 : 164
  const columns = Math.max(MIN_COLUMNS, Math.floor((availableWidth + CARD_GAP) / (minWidth + CARD_GAP)))
  const cardWidth = Math.max(0, (availableWidth - CARD_GAP * (columns - 1)) / columns)
  return { columns, cardWidth }
}

type GalleryProps = {
  texts: PreviewTexts
  selectedId: ScreenId
  onSelect: (id: ScreenId) => void
  view: ViewSettings
}

/** Every screen the tag can show, grouped by meaning. */
export function Gallery({ texts, selectedId, onSelect, view }: GalleryProps) {
  const cards = useRef(new Map<string, HTMLButtonElement>())
  const galleryRef = useRef<HTMLDivElement>(null)
  const { columns, cardWidth } = fitCards(useElementSize(galleryRef).width, view)

  useArrowKeys((step) => {
    const index = SCREENS.findIndex(({ id }) => id === selectedId)
    const next = SCREENS[(index + step + SCREENS.length) % SCREENS.length]
    const nextCard = cards.current.get(next.id)
    const isCardFocused = [...cards.current.values()].some((card) => card === document.activeElement)
    onSelect(next.id)
    nextCard?.scrollIntoView({ block: 'nearest' })
    if (isCardFocused) nextCard?.focus({ preventScroll: true })
  })

  return (
    <div ref={galleryRef}>
      {SECTIONS.map(({ id, screens }) => (
        <section key={id} className={styles.section}>
          <h2 className={styles.title}>
            {texts.sections[id].title} <span className={styles.note}>{texts.sections[id].note}</span>
          </h2>
          <ul
            className={styles.cards}
            style={{ gridTemplateColumns: `repeat(${columns}, ${cardWidth}px)`, columnGap: CARD_GAP }}
          >
            {screens.map((screen) => (
              <ScreenCard
                key={screen.id}
                ref={(card) => {
                  if (card) cards.current.set(screen.id, card)
                  return () => {
                    cards.current.delete(screen.id)
                  }
                }}
                screenId={screen.id}
                text={texts.screens[screen.id]}
                view={view}
                width={cardWidth}
                timeOffset={SCREENS.indexOf(screen) * TIME_OFFSET}
                isSelected={screen.id === selectedId}
                onSelect={() => onSelect(screen.id)}
              />
            ))}
          </ul>
        </section>
      ))}
    </div>
  )
}
