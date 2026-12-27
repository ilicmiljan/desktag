export function findById<T extends { id: string }>(items: readonly T[], id: T['id']): T {
  const item = items.find((candidate) => candidate.id === id)
  if (!item) throw new Error(`Unknown id: ${id}`)
  return item
}
