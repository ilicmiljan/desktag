import { type CSSProperties, useRef, useState } from 'react'
import { BOARDS, panelWidthMm } from '../../data/boards'
import { getGroup, type GroupId } from '../../data/groups'
import { useElementSize } from '../../hooks/useElementSize'
import type { Texts } from '../../i18n/texts'
import { getScreen } from '../../screens'
import type { ScreenId } from '../../screens/screen'
import { ButtonLink } from '../ButtonLink'
import { FramedTag } from '../FramedTag'
import { OptionGroup } from '../OptionGroup'
import styles from './Hero.module.css'
import { UsbCable } from './UsbCable'

/** One of each color. */
const STATUS_IDS: readonly ScreenId[] = ['free', 'lunch', 'busy', 'ooto']

/** The red and the violet of the tags are too dark for the dark text of the page. */
const LIGHTER_BACKGROUNDS: Partial<Record<GroupId, string>> = { no: '#FF8D87', away: '#B8AAFF' }

const FRAME_WIDTH = 8
const GAP = 24
const MAX_PIXELS_PER_MM = 9
const TOTAL_WIDTH_MM = BOARDS.reduce((total, board) => total + panelWidthMm(board, true), 0)

/** Both boards at the same scale, so their sizes compare fairly. */
function fitBoards(availableWidth: number) {
  const panelSpace = availableWidth - GAP - BOARDS.length * 2 * FRAME_WIDTH
  return Math.min(MAX_PIXELS_PER_MM, panelSpace / TOTAL_WIDTH_MM)
}

type HeroProps = {
  texts: Texts['landing']['hero']
  screens: Texts['screens']
  previewHref: string
  customizeHref: string
}

/** The introduction, in the color of the status on the tags. */
export function Hero({ texts, screens, previewHref, customizeHref }: HeroProps) {
  const [statusId, setStatusId] = useState<ScreenId>('free')
  const [isPluggedIn, setIsPluggedIn] = useState(false)
  const tagsRef = useRef<HTMLDivElement>(null)
  const pixelsPerMm = fitBoards(useElementSize(tagsRef).width)

  const { id: groupId, base, ink } = getGroup(getScreen(statusId).groupId)
  const colors = {
    '--background': LIGHTER_BACKGROUNDS[groupId] ?? base,
    '--text': ink,
    '--text-muted': ink,
  } as CSSProperties

  return (
    <section className={styles.hero} style={colors}>
      <div className={styles.content}>
        <div>
          <h1 className={styles.title}>{texts.title}</h1>
          <p className={styles.intro}>
            {texts.intro}{' '}
            <a
              className={styles.makeItYours}
              href={customizeHref}
              onPointerEnter={() => setIsPluggedIn(true)}
              onPointerLeave={() => setIsPluggedIn(false)}
              onFocus={() => setIsPluggedIn(true)}
              onBlur={() => setIsPluggedIn(false)}
            >
              {texts.makeItYours}
            </a>
            .
          </p>
          <div className={styles.actions}>
            <ButtonLink href="#build">{texts.build}</ButtonLink>
            <ButtonLink href={previewHref} variant="secondary">
              {texts.preview}
            </ButtonLink>
          </div>
        </div>

        <div className={styles.demo}>
          <div ref={tagsRef} className={styles.tags} style={{ gap: GAP }}>
            {/* The size is only known in the browser. */}
            {pixelsPerMm > 0 &&
              BOARDS.map((board) => (
                <div key={board.id} className={styles.board}>
                  <FramedTag
                    screenId={statusId}
                    text={screens[statusId]}
                    view={{ board: board.id, upright: true, look: 'character' }}
                    width={panelWidthMm(board, true) * pixelsPerMm}
                    frameWidth={FRAME_WIDTH}
                  />
                  {board.isRound && <UsbCable isPluggedIn={isPluggedIn} />}
                </div>
              ))}
          </div>
          <OptionGroup
            label={texts.status}
            value={statusId}
            options={STATUS_IDS.map((id) => ({ id, name: screens[id].headline }))}
            onChange={setStatusId}
          />
        </div>
      </div>
    </section>
  )
}
