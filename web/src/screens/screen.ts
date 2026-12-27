import type { GroupId } from '../data/groups'
import type { Texts } from '../i18n/texts'
import type { Scene } from '../tag/scene'

export type ScreenId = keyof Texts['screens']

/** What a screen says. */
export type ScreenText = { headline: string; detail: string }

/** Something the tag can show: its color and its artwork. The texts are in `src/i18n`, under its id. */
export type TagScreen = Scene & {
  id: ScreenId
  groupId: GroupId
}

/** Stays on the tag until your status changes. */
export type Status = TagScreen & {
  /** The first screen shown after a tap. */
  tapResponse: TagScreen
}

/** What a screen says to people who can't see it. */
export const readAloud = ({ headline, detail }: ScreenText) => `${headline}, ${detail}`
