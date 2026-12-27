// The browser that the tests run in can't load fonts.
Object.defineProperty(document, 'fonts', { value: { load: async () => [] } })
