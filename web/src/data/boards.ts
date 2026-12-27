import { findById } from './findById'

export type BoardId = 'waffle' | 'pancake'

export type Board = {
  id: BoardId
  /** What DeskTag calls the board. */
  name: string
  /** The exact board to get. */
  product: string
  productUrl: string
  /** Panel size in pixels, held upright. */
  width: number
  height: number
  diagonalInches: number
  /** Corner radius of the glass in pixels. Estimated, not measured on a board. */
  cornerRadius: number
  isRound: boolean
}

export const BOARDS: readonly Board[] = [
  {
    id: 'waffle',
    name: 'Waffle',
    product: 'Waveshare ESP32-S3-Touch-AMOLED-1.64',
    productUrl: 'https://www.waveshare.com/product/esp32-s3-touch-amoled-1.64.htm',
    width: 280,
    height: 456,
    diagonalInches: 1.64,
    cornerRadius: 44,
    isRound: false,
  },
  {
    id: 'pancake',
    name: 'Pancake',
    product: 'Waveshare ESP32-S3-Touch-LCD-1.46',
    productUrl: 'https://www.waveshare.com/esp32-s3-touch-lcd-1.46b.htm',
    width: 412,
    height: 412,
    diagonalInches: 1.46,
    cornerRadius: 206,
    isRound: true,
  },
]

const MM_PER_INCH = 25.4

export const getBoard = (id: BoardId) => findById(BOARDS, id)

export function pixelsPerMm(board: Board) {
  const diagonal = board.isRound ? board.width : Math.hypot(board.width, board.height)
  return diagonal / (board.diagonalInches * MM_PER_INCH)
}

/** Panel size in pixels for the chosen orientation. */
export function panelSize(board: Board, upright: boolean) {
  return upright ? { width: board.width, height: board.height } : { width: board.height, height: board.width }
}

/** Width of the panel in millimeters for the chosen orientation. */
export function panelWidthMm(board: Board, upright: boolean) {
  return panelSize(board, upright).width / pixelsPerMm(board)
}

/** Corner radius when the panel is shown `width` wide. */
export function cornerRadiusAt(width: number, board: Board, upright: boolean) {
  return (board.cornerRadius * width) / panelSize(board, upright).width
}
