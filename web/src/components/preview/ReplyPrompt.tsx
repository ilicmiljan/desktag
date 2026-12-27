import { type RefObject, useId, useLayoutEffect, useRef } from 'react'
import type { PreviewTexts } from '../../i18n/texts'
import { REPLIES } from '../../screens'
import type { ScreenId } from '../../screens/screen'
import styles from './ReplyPrompt.module.css'

type ReplyPromptProps = {
  texts: PreviewTexts
  onReply: (responseId: ScreenId) => void
  onIgnore: () => void
  /** Gets the keyboard focus when the prompt disappears while it has it. */
  returnFocusTo: RefObject<HTMLElement | null>
}

/** The notification that appears on your computer when someone taps the tag. */
export function ReplyPrompt({ texts, onReply, onIgnore, returnFocusTo }: ReplyPromptProps) {
  const titleId = useId()
  const promptRef = useRef<HTMLDivElement>(null)

  // The cleanup of a layout effect runs while the prompt is still on the page and has its focus.
  useLayoutEffect(() => {
    const prompt = promptRef.current
    const target = returnFocusTo.current
    return () => {
      if (prompt?.contains(document.activeElement)) target?.focus({ preventScroll: true })
    }
  }, [returnFocusTo])

  return (
    <div ref={promptRef} className={styles.prompt} role="group" aria-labelledby={titleId} data-ignore-arrow-keys>
      <strong id={titleId} className={styles.title}>
        {texts.preview.knock.title}
      </strong>
      <div className={styles.actions}>
        {REPLIES.map(({ id }) => (
          <button key={id} type="button" className={styles.reply} onClick={() => onReply(id)}>
            {texts.screens[id].headline}
          </button>
        ))}
        <button type="button" className={styles.ignore} onClick={onIgnore}>
          {texts.preview.knock.ignore}
        </button>
      </div>
    </div>
  )
}
