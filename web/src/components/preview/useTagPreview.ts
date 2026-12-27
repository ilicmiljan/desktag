import { useEffect, useState } from 'react'
import { getScreen, isStatus, STATUSES } from '../../screens'
import { knockedScreen } from '../../screens/knocked'
import type { ScreenId } from '../../screens/screen'

const RESPONSE_DURATION_MS = 5_000
/** How long the tag waits for your reply. */
const KNOCK_DURATION_MS = 60_000

/** The selected screen, and the response shown in its place after a tap. */
export function useTagPreview() {
  const [selectedId, setSelectedId] = useState(STATUSES[0].id)
  const [responseId, setResponseId] = useState<ScreenId | null>(null)
  const isWaitingForReply = responseId === knockedScreen.id

  useEffect(() => {
    if (!responseId) return
    const duration = isWaitingForReply ? KNOCK_DURATION_MS : RESPONSE_DURATION_MS
    const timer = setTimeout(() => setResponseId(null), duration)
    return () => clearTimeout(timer)
  }, [responseId, isWaitingForReply])

  const selected = getScreen(selectedId)
  const shown = responseId ? getScreen(responseId) : selected
  const tapResponse = !responseId && isStatus(selected) ? selected.tapResponse : null

  return {
    selected,
    shown,
    /** A knock keeps the color of the current status. */
    shownGroupId: isWaitingForReply ? selected.groupId : shown.groupId,
    isResponding: responseId !== null,
    isWaitingForReply,
    canTap: tapResponse !== null,
    select: (id: ScreenId) => {
      setSelectedId(id)
      setResponseId(null)
    },
    tap: () => {
      if (tapResponse) setResponseId(tapResponse.id)
    },
    reply: (id: ScreenId) => setResponseId(id),
    ignore: () => setResponseId(null),
  }
}

export type TagPreviewState = ReturnType<typeof useTagPreview>
