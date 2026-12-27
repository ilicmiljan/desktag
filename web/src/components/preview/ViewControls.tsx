import { BOARDS, getBoard } from '../../data/boards'
import type { PreviewTexts } from '../../i18n/texts'
import { LOOKS } from '../../tag/palette'
import { OptionGroup } from '../OptionGroup'
import { MAX_FPS, MIN_FPS, type ViewSettings } from './useViewSettings'
import styles from './ViewControls.module.css'

const ORIENTATIONS = ['upright', 'sideways'] as const

type ViewControlsProps = {
  texts: PreviewTexts
  view: ViewSettings
  onChange: (change: Partial<ViewSettings>) => void
}

export function ViewControls({ texts, view, onChange }: ViewControlsProps) {
  return (
    <div className={styles.controls}>
      <OptionGroup
        label={texts.preview.board}
        value={view.board}
        options={BOARDS.map(({ id, name }) => ({ id, name: `${name}, ${texts.boards[id]}` }))}
        onChange={(board) => onChange({ board })}
      />
      {!getBoard(view.board).isRound && (
        <OptionGroup
          label={texts.preview.orientation}
          value={view.upright ? 'upright' : 'sideways'}
          options={ORIENTATIONS.map((id) => ({ id, name: texts.preview[id] }))}
          onChange={(orientation) => onChange({ upright: orientation === 'upright' })}
        />
      )}
      <OptionGroup
        label={texts.preview.look}
        value={view.look}
        options={LOOKS.map((id) => ({ id, name: texts.preview.looks[id] }))}
        onChange={(look) => onChange({ look })}
      />
      <label className={styles.frameRate}>
        <input
          type="range"
          min={MIN_FPS}
          max={MAX_FPS}
          step={5}
          value={view.fps}
          aria-label={texts.preview.framesPerSecond}
          onChange={(event) => onChange({ fps: event.target.valueAsNumber })}
        />
        <span className={styles.frameRateValue}>{view.fps} fps</span>
      </label>
    </div>
  )
}
