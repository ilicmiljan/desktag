import { useRef } from 'react'
import type { PreviewTexts } from '../../i18n/texts'
import type { ScreenId } from '../../screens/screen'
import { Gallery } from './Gallery'
import styles from './PreviewPage.module.css'
import { TagPreview } from './TagPreview'
import { useTagPreview } from './useTagPreview'
import { useViewSettings } from './useViewSettings'
import { ViewControls } from './ViewControls'

/** The tag, its settings and every screen it can show. */
export function PreviewPage({ texts }: { texts: PreviewTexts }) {
  const [view, updateView] = useViewSettings()
  const preview = useTagPreview()
  const previewRef = useRef<HTMLDivElement>(null)

  const selectScreen = (id: ScreenId) => {
    preview.select(id)
    // On phones, the tag is above the cards and can be out of view.
    previewRef.current?.scrollIntoView({ block: 'nearest' })
  }

  return (
    <main className={styles.page}>
      <div className={styles.previewColumn}>
        <header className={styles.header}>
          <h1>{texts.preview.title}</h1>
          <p className={styles.intro}>{texts.preview.intro}</p>
        </header>
        <div ref={previewRef} className={styles.preview}>
          <ViewControls texts={texts} view={view} onChange={updateView} />
          <TagPreview texts={texts} preview={preview} view={view} />
        </div>
      </div>
      <div className={styles.galleryColumn}>
        <Gallery texts={texts} selectedId={preview.selected.id} onSelect={selectScreen} view={view} />
      </div>
    </main>
  )
}
