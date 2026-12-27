import type { APIRoute } from 'astro'
import { SITE_URL } from '../data/project'

/** Lets search engines read every page, and tells them where the list of pages is. */
export const GET: APIRoute = () => new Response(`User-agent: *\nAllow: /\n\nSitemap: ${SITE_URL}/sitemap-index.xml\n`)
