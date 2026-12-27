import { findById } from '../data/findById'
import { type GroupId, GROUPS } from '../data/groups'
import { brbScreen } from './brb'
import { busyScreen } from './busy'
import { callScreen } from './call'
import { coffeeScreen } from './coffee'
import { comingScreen } from './coming'
import { deadlineScreen } from './deadline'
import { fiveMinutesScreen } from './fiveMinutes'
import { focusScreen } from './focus'
import { freeScreen } from './free'
import { goneScreen } from './gone'
import { knockedScreen } from './knocked'
import { lunchScreen } from './lunch'
import { meetingScreen } from './meeting'
import { ootoScreen } from './ooto'
import { quickScreen } from './quick'
import type { ScreenId, Status, TagScreen } from './screen'
import { sorryScreen } from './sorry'
import { urgentScreen, urgentSoonScreen } from './urgent'
import { wfhScreen } from './wfh'

/** A tap on one of these shows its `tapResponse`. */
export const STATUSES: readonly Status[] = [
  freeScreen,
  coffeeScreen,
  quickScreen,
  brbScreen,
  lunchScreen,
  meetingScreen,
  busyScreen,
  focusScreen,
  callScreen,
  deadlineScreen,
  wfhScreen,
  ootoScreen,
  goneScreen,
]

/** What you can answer when someone taps the tag. */
export const REPLIES: readonly TagScreen[] = [comingScreen, fiveMinutesScreen, sorryScreen]

type Section = { id: GroupId | 'tapAtDesk' | 'tapWhileAway'; screens: readonly TagScreen[] }

/** The gallery, from top to bottom. */
export const SECTIONS: readonly Section[] = [
  ...GROUPS.map(({ id }) => ({ id, screens: STATUSES.filter(({ groupId }) => groupId === id) })),
  { id: 'tapAtDesk', screens: [knockedScreen, ...REPLIES] },
  { id: 'tapWhileAway', screens: [urgentSoonScreen, urgentScreen] },
]

/** Every screen, in the order of the gallery. */
export const SCREENS = SECTIONS.flatMap(({ screens }) => screens)

export const getScreen = (id: ScreenId) => findById(SCREENS, id)

export const isStatus = (screen: TagScreen): screen is Status => 'tapResponse' in screen
