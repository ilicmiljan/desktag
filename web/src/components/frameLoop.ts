/** Calls `draw` up to `fps` times per second. Returns a function that stops it. */
export function animate(fps: number, draw: (now: number) => void) {
  const interval = 1000 / fps
  let nextFrameAt = 0

  const runFrame = (now: number) => {
    requestId = requestAnimationFrame(runFrame)
    // Frames can come a little early, so a millisecond doesn't count.
    if (now < nextFrameAt - 1) return
    // Adding to the previous target keeps the average right when the display can't divide evenly by the rate.
    nextFrameAt = Math.max(nextFrameAt + interval, now)
    draw(now)
  }

  let requestId = requestAnimationFrame(runFrame)
  return () => cancelAnimationFrame(requestId)
}
