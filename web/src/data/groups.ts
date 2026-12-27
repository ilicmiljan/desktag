import { findById } from './findById'

export type GroupId = 'yes' | 'soon' | 'no' | 'away'

export type Group = {
  id: GroupId
  /** Main color of the group. */
  base: string
  /** Dark partner of the base color, for eyes and text. */
  ink: string
  blush: string
  /** Highlight for small details. */
  accent: string
}

/** Each color answers one question: can I talk to you? */
export const GROUPS: readonly Group[] = [
  {
    id: 'yes',
    base: '#48E070',
    ink: '#052B14',
    blush: '#FF8F9C',
    accent: '#FFE14D',
  },
  {
    id: 'soon',
    base: '#FFB520',
    ink: '#3A1F00',
    blush: '#FF7A4F',
    accent: '#FF5B45',
  },
  {
    id: 'no',
    base: '#FF4F45',
    ink: '#3A0508',
    blush: '#C9182E',
    accent: '#FFC93D',
  },
  {
    id: 'away',
    base: '#9A86FF',
    ink: '#170B4D',
    blush: '#FF8FD0',
    accent: '#FFD84D',
  },
]

export const getGroup = (id: GroupId) => findById(GROUPS, id)
