import { useEffect, useState } from 'react'
import { BOLD, fontOf } from '../tag/fonts'

/** Whether the font of the tags has loaded. Text on a canvas doesn't change to it by itself. */
export function useTagFont() {
  const [isLoaded, setIsLoaded] = useState(false)

  useEffect(() => {
    const finish = () => setIsLoaded(true)
    // Asks for a Latin letter, because the font has a file for each alphabet. If it can't load, tags use the fallback font.
    document.fonts.load(fontOf(BOLD, 40), 'A').then(finish, finish)
  }, [])

  return isLoaded
}
