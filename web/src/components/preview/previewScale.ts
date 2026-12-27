import { BOARDS, pixelsPerMm } from '../../data/boards'

/** Space on the stage for the frame and around the tag. */
const STAGE_MARGIN = 48
const LARGEST_BOARD_MM = Math.max(...BOARDS.map((board) => Math.max(board.width, board.height) / pixelsPerMm(board)))

/** A typical laptop display, used to simulate distance. */
const LAPTOP_PIXELS_PER_MM = 5
const LAPTOP_DISTANCE_M = 0.55

/** CSS pixels per millimeter of board. All boards share the scale of the largest, so their sizes compare fairly. */
export function previewScale(stage: { width: number; height: number }) {
  return Math.max(0, Math.min(stage.width, stage.height) - STAGE_MARGIN) / LARGEST_BOARD_MM
}

/** How much to shrink the tag so it looks as small as it would from `meters` away. */
export function distanceScale(meters: number, cssPixelsPerMm: number) {
  return Math.min(1, (LAPTOP_PIXELS_PER_MM * LAPTOP_DISTANCE_M) / meters / cssPixelsPerMm)
}
