import { docsLoader } from '@astrojs/starlight/loaders'
import { docsSchema } from '@astrojs/starlight/schema'
import { defineCollection } from 'astro:content'
import { glob } from 'astro/loaders'
import { z } from 'astro/zod'

export const collections = {
  docs: defineCollection({ loader: docsLoader(), schema: docsSchema() }),
  // One file per language.
  privacy: defineCollection({
    loader: glob({ pattern: '*.mdx', base: './src/content/privacy' }),
    schema: z.object({ title: z.string(), description: z.string() }),
  }),
}
