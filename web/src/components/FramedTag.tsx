import { cornerRadiusAt, getBoard } from '../data/boards'
import type { ScreenId, ScreenText } from '../screens/screen'
import styles from './FramedTag.module.css'
import { TagCanvas, type TagView } from './TagCanvas'

type FramedTagProps = {
  screenId: ScreenId
  text: ScreenText
  view: TagView
  /** Width of the panel in CSS pixels, without the frame. */
  width: number
  frameWidth: number
}

/** A live tag inside the black edge of the board. */
export function FramedTag({ screenId, text, view, width, frameWidth }: FramedTagProps) {
  const borderRadius = cornerRadiusAt(width, getBoard(view.board), view.upright) + frameWidth
  return (
    <div className={styles.frame} style={{ padding: frameWidth, borderRadius }}>
      <TagCanvas screenId={screenId} text={text} view={view} width={width} />
    </div>
  )
}
