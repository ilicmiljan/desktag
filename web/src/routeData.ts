import { defineRouteMiddleware } from '@astrojs/starlight/route-data'
import { localize } from './i18n/localize'
import { listSharedHeadTags } from './layouts/sharedHeadTags'

/** Adds to the head of the docs what the other pages get from `Layout.astro`. */
export const onRequest = defineRouteMiddleware((context) => {
  const { language } = localize(context)
  context.locals.starlightRoute.head.push(...listSharedHeadTags(language.lang))
})
