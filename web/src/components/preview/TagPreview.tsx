import { type CSSProperties, useRef, useState } from 'react'
import { cornerRadiusAt, getBoard, panelWidthMm } from '../../data/boards'
import { useElementSize } from '../../hooks/useElementSize'
import { fill, type PreviewTexts } from '../../i18n/texts'
import { readAloud } from '../../screens/screen'
import { OptionGroup } from '../OptionGroup'
import { TagCanvas } from '../TagCanvas'
import { distanceScale, previewScale } from './previewScale'
import { ReplyPrompt } from './ReplyPrompt'
import styles from './TagPreview.module.css'
import type { TagPreviewState } from './useTagPreview'
import type { ViewSettings } from './useViewSettings'

const FRAME_WIDTH = 9
const CLOSE_UP = 0

function getHintId({ canTap, isResponding }: TagPreviewState) {
  if (canTap) return 'tap'
  return isResponding ? 'responding' : 'response'
}

type TagPreviewProps = {
  texts: PreviewTexts
  preview: TagPreviewState
  view: ViewSettings
}

/** The selected screen on a life-like tag that can be tapped. */
export function TagPreview({ texts, preview, view }: TagPreviewProps) {
  const { shown, canTap, isWaitingForReply } = preview
  const [distance, setDistance] = useState(CLOSE_UP)
  const stageRef = useRef<HTMLDivElement>(null)
  const tagRef = useRef<HTMLButtonElement>(null)

  const board = getBoard(view.board)
  const cssPixelsPerMm = previewScale(useElementSize(stageRef))
  const width = panelWidthMm(board, view.upright) * cssPixelsPerMm
  const slotStyle = {
    '--distance-scale': distance === CLOSE_UP ? 1 : distanceScale(distance, cssPixelsPerMm),
  } as CSSProperties

  const shownText = texts.screens[shown.id]
  const text = readAloud(shownText)
  const hintFrom = (from: string) => fill(texts.preview.distanceHint, { distance: from })
  // The ids are meters.
  const distances = [
    { id: CLOSE_UP, name: texts.preview.closeUp },
    { id: 0.6, name: texts.preview.atTheDesk, hint: hintFrom('60 cm') },
    { id: 2, name: '2 m', hint: hintFrom('2 m') },
    { id: 5, name: '5 m', hint: hintFrom('5 m') },
  ]

  return (
    <>
      <div ref={stageRef} className={styles.stage}>
        <div className={styles.slot} style={slotStyle}>
          <button
            ref={tagRef}
            type="button"
            className={styles.tag}
            style={{
              padding: FRAME_WIDTH,
              borderRadius: cornerRadiusAt(width, board, view.upright) + FRAME_WIDTH,
            }}
            aria-disabled={!canTap}
            aria-label={canTap ? fill(texts.preview.tap, { text }) : text}
            onClick={preview.tap}
          >
            <TagCanvas screenId={shown.id} text={shownText} groupId={preview.shownGroupId} view={view} width={width} />
          </button>
        </div>
      </div>
      <p className="visually-hidden" role="status">
        {fill(texts.preview.shown, { text })}
      </p>

      <div className={styles.footer}>
        {isWaitingForReply ? (
          <ReplyPrompt texts={texts} onReply={preview.reply} onIgnore={preview.ignore} returnFocusTo={tagRef} />
        ) : (
          <>
            <p className={styles.hint}>{texts.preview.hints[getHintId(preview)]}</p>
            <OptionGroup label={texts.preview.distance} value={distance} options={distances} onChange={setDistance} />
          </>
        )}
      </div>
    </>
  )
}
