import { useEffect, useRef } from 'react'
import { type BoardId, cornerRadiusAt, getBoard, panelSize } from '../data/boards'
import { getGroup, type GroupId } from '../data/groups'
import { usePixelRatio } from '../hooks/usePixelRatio'
import { useReducedMotion } from '../hooks/useReducedMotion'
import { useTagFont } from '../hooks/useTagFont'
import { getScreen } from '../screens'
import { readAloud, type ScreenId, type ScreenText } from '../screens/screen'
import { createLayout } from '../tag/layout'
import { createPalette, type Look } from '../tag/palette'
import type { Pose } from '../tag/pose'
import { drawTag } from '../tag/render'
import { animate } from './frameLoop'
import styles from './TagCanvas.module.css'

const MAX_PIXEL_RATIO = 3
/** The moment shown when animation is off. */
const STILL_FRAME = { time: 1.3, sinceChange: Infinity }

/** How the tag is shown. */
export type TagView = { board: BoardId; upright: boolean; look: Look; fps?: number }

type TagCanvasProps = {
  screenId: ScreenId
  text: ScreenText
  /** Shows the screen in the color of another group. */
  groupId?: GroupId
  view: TagView
  /** Displayed width in CSS pixels. */
  width: number
  /** Seconds to run ahead of the clock. */
  timeOffset?: number
}

/** One tag screen, laid out in panel pixels and drawn sharp at any size. */
export function TagCanvas({ screenId, text, groupId, view, width, timeOffset = 0 }: TagCanvasProps) {
  const screen = getScreen(screenId)
  const colors = getGroup(groupId ?? screen.groupId)
  const { upright, look, fps = 30 } = view
  const board = getBoard(view.board)
  const panel = panelSize(board, upright)
  const scale = width / panel.width
  const pixelRatio = Math.min(MAX_PIXEL_RATIO, usePixelRatio())

  const canvasRef = useRef<HTMLCanvasElement>(null)
  const isStill = useReducedMotion()
  const isFontLoaded = useTagFont()
  const transition = useRef({
    screenId: screen.id,
    changedAt: -Infinity,
    previousPose: null as Pose | null,
    lastPose: null as Pose | null,
  })

  useEffect(() => {
    const canvas = canvasRef.current
    const ctx = canvas?.getContext('2d')
    if (!canvas || !ctx || !isFontLoaded) return

    const change = transition.current
    if (change.screenId !== screen.id) {
      change.screenId = screen.id
      change.changedAt = performance.now() / 1000
      change.previousPose = change.lastPose
    }

    const layout = createLayout(ctx, board, upright, text)
    const palette = createPalette(colors, look)
    canvas.width = Math.round(layout.width * scale * pixelRatio)
    canvas.height = Math.round(layout.height * scale * pixelRatio)

    const draw = (now: number) => {
      ctx.setTransform(canvas.width / layout.width, 0, 0, canvas.height / layout.height, 0, 0)
      const seconds = now / 1000
      const frame = isStill ? STILL_FRAME : { time: seconds + timeOffset, sinceChange: seconds - change.changedAt }
      change.lastPose = drawTag(
        ctx,
        { scene: screen, layout, palette },
        { ...frame, previousPose: change.previousPose },
      )
    }

    const drawNow = () => draw(performance.now())
    drawNow()
    // The browser empties the canvas when the graphics driver restarts.
    canvas.addEventListener('contextrestored', drawNow)

    let isVisible = true
    const observer = new IntersectionObserver((entries) => (isVisible = entries[entries.length - 1].isIntersecting), {
      rootMargin: '80px',
    })
    observer.observe(canvas)
    const stopAnimation = isStill
      ? null
      : animate(fps, (now) => {
          if (isVisible) draw(now)
        })

    return () => {
      stopAnimation?.()
      observer.disconnect()
      canvas.removeEventListener('contextrestored', drawNow)
    }
  }, [screen, text, colors, board, upright, look, fps, scale, pixelRatio, timeOffset, isStill, isFontLoaded])

  return (
    <canvas
      ref={canvasRef}
      className={styles.canvas}
      role="img"
      aria-label={readAloud(text)}
      style={{ width, height: panel.height * scale, borderRadius: cornerRadiusAt(width, board, upright) }}
    />
  )
}
