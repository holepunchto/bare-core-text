const test = require('brittle')
const { AttributedString } = require('bare-foundation')
const { Path } = require('bare-core-graphics')
const {
  Framesetter,
  FrameClippingPathsAttributeName,
  FramePathClippingPathAttributeName,
  FramePathFillRuleAttributeName,
  FramePathFillRule,
  FramePathWidthAttributeName,
  FrameProgression,
  FrameProgressionAttributeName
} = require('.')

const text = 'The quick brown fox jumps over the lazy dog'

function rect(width, height) {
  return Path.createWithRect(0, 0, width, height, null)
}

test('a framesetter suggests the size that text needs and what fits', (t) => {
  const framesetter = Framesetter.createWithAttributedString(new AttributedString(text))

  const wide = framesetter.suggestFrameSizeWithConstraints(0, 0, null, Infinity, Infinity)

  t.alike(wide.fitRange, { location: 0, length: text.length })

  const narrow = framesetter.suggestFrameSizeWithConstraints(0, 0, null, 60, Infinity)

  t.ok(narrow.result.width <= 60, 'within the width')
  t.ok(narrow.result.height > wide.result.height, 'wraps onto more lines')

  const short = framesetter.suggestFrameSizeWithConstraints(0, 0, null, 60, wide.result.height)

  t.ok(short.fitRange.length < text.length, 'leaves out what does not fit')

  const part = framesetter.suggestFrameSizeWithConstraints(4, 5, null, Infinity, Infinity)

  t.alike(part.fitRange, { location: 4, length: 5 })
  t.ok(part.result.width < wide.result.width, 'measures only the range')
})

test('a frame lays out lines in a path', (t) => {
  const framesetter = Framesetter.createWithAttributedString(new AttributedString(text))

  const frame = framesetter.createFrame(0, 0, rect(60, 1000), null)

  const lines = frame.getLines()

  t.ok(lines.length > 1, 'wraps')

  let location = 0

  for (const line of lines) {
    const range = line.getStringRange()

    t.is(range.location, location)

    location += range.length
  }

  t.is(location, text.length, 'every character is on a line')
  t.alike(frame.getVisibleStringRange(), { location: 0, length: text.length })

  const short = framesetter.createFrame(0, 0, rect(60, lines.length), null)

  t.ok(short.getVisibleStringRange().length < text.length, 'shows only what fits')
})

test('a frame gives the same lines each time, and each frame is new', (t) => {
  const framesetter = Framesetter.createWithAttributedString(new AttributedString(text))

  const frame = framesetter.createFrame(0, 0, rect(60, 1000), null)

  t.is(frame.getLines()[0], frame.getLines()[0])
  t.not(framesetter.createFrame(0, 0, rect(60, 1000), null), frame)
})

test('a range that does not lie within the string fits nothing and makes no frame', (t) => {
  const framesetter = Framesetter.createWithAttributedString(new AttributedString(text))

  const outside = framesetter.suggestFrameSizeWithConstraints(text.length + 5, 10, null, 100, 100)

  t.alike(outside.fitRange, { location: 0, length: 0 })
  t.is(framesetter.createFrame(text.length + 5, 10, rect(100, 100), null), null)

  const past = framesetter.suggestFrameSizeWithConstraints(text.length - 3, 10, null, 100, 100)

  t.alike(past.fitRange, { location: 0, length: 0 }, 'starting inside it')
  t.is(framesetter.createFrame(text.length - 3, 10, rect(100, 100), null), null)
})

test('frame attributes change how a frame lays out lines', (t) => {
  const framesetter = Framesetter.createWithAttributedString(new AttributedString(text))

  const across = framesetter.createFrame(0, 0, rect(1000, 60), null)
  const down = framesetter.createFrame(0, 0, rect(1000, 60), {
    [FrameProgressionAttributeName]: FrameProgression.RightToLeft
  })

  t.is(across.getLines().length, 1)
  t.ok(down.getLines().length > 1, 'vertical lines wrap at the height')

  const { result } = framesetter.suggestFrameSizeWithConstraints(
    0,
    0,
    { [FrameProgressionAttributeName]: FrameProgression.RightToLeft },
    Infinity,
    Infinity
  )

  t.ok(result.height > result.width, 'and are measured down')
})

test('a clipping path that covers the frame leaves no room for text', (t) => {
  const framesetter = Framesetter.createWithAttributedString(new AttributedString(text))

  const clipped = [
    { [FrameClippingPathsAttributeName]: [rect(1000, 60)] },
    {
      [FrameClippingPathsAttributeName]: [
        {
          [FramePathClippingPathAttributeName]: rect(1000, 60),
          [FramePathFillRuleAttributeName]: FramePathFillRule.WindingNumber,
          [FramePathWidthAttributeName]: 0
        }
      ]
    },
    { [FramePathClippingPathAttributeName]: rect(1000, 60) }
  ]

  for (const attributes of clipped) {
    const frame = framesetter.createFrame(0, 0, rect(1000, 60), attributes)

    t.ok(frame.getVisibleStringRange().length < text.length)
  }
})

test('arguments of the wrong type throw', (t) => {
  const string = new AttributedString(text)
  const framesetter = Framesetter.createWithAttributedString(string)

  t.exception.all(() => new Framesetter(), TypeError)
  t.exception.all(() => Framesetter.createWithAttributedString(rect(10, 10)), TypeError)
  t.exception.all(() => framesetter.createFrame(0, 0, string, null), TypeError)
  t.exception.all(() => framesetter.createFrame(0, 0, rect(10, 10), 5), TypeError)
  t.exception.all(
    () => framesetter.createFrame(0, 0, rect(10, 10), { date: new Date() }),
    TypeError
  )
  t.exception.all(
    () => framesetter.suggestFrameSizeWithConstraints(0, 0, [], Infinity, Infinity),
    TypeError
  )
  t.exception.all(() => framesetter.createFrame(0.5, 0, rect(10, 10), null), TypeError)
  t.exception.all(() => framesetter.createFrame(0, 0, null, null), TypeError)
})
