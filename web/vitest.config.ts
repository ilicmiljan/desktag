/// <reference types="vitest/config" />
import { getViteConfig } from 'astro/config'

export default getViteConfig({
  test: {
    environment: 'happy-dom',
    // The tests that read finished pages don't need their styles.
    environmentOptions: { happyDOM: { settings: { handleDisabledFileLoadingAsSuccess: true } } },
    // Lets Testing Library remove what a test rendered before the next one starts.
    globals: true,
    setupFiles: 'src/testSetup.ts',
  },
})
