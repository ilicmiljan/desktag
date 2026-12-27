import { type Ref, useId } from 'react'
import { cornerRadiusAt, getBoard } from '../../data/boards'
import type { Texts } from '../../i18n/texts'
import type { ScreenId } from '../../screens/screen'
import { TagCanvas } from '../TagCanvas'
import styles from './ScreenCard.module.css'
import type { ViewSettings } from './useViewSettings'

type ScreenCardProps = {
  ref: Ref<HTMLButtonElement>
  screenId: ScreenId
  text: Texts['screens'][ScreenId]
  view: ViewSettings
  width: number
  timeOffset: number
  isSelected: boolean
  onSelect: () => void
}

export function ScreenCard({ ref, screenId, text, view, width, timeOffset, isSelected, onSelect }: ScreenCardProps) {
  const captionId = useId()
  return (
    <li>
      <button
        ref={ref}
        type="button"
        className={styles.card}
        style={{ borderRadius: cornerRadiusAt(width, getBoard(view.board), view.upright) }}
        aria-pressed={isSelected}
        aria-describedby={captionId}
        onClick={onSelect}
      >
        <TagCanvas screenId={screenId} text={text} view={view} width={width} timeOffset={timeOffset} />
      </button>
      <p id={captionId} className={styles.caption}>
        {text.trigger}
      </p>
    </li>
  )
}
