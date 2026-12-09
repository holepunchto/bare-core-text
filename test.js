const { test } = require('bare-tap')
const { AttributedString } = require('bare-foundation')
const BezierPath = require('bare-app-kit/bezier-path')
const { Framesetter } = require('.')

const text = 'The quick brown fox jumps over the lazy dog'

function rect(width, height) {
  return BezierPath.bezierPathWithRect(0, 0, width, height)
}

test('a framesetter suggests the size that text needs and what fits', (t) => {
  const framesetter = Framesetter.createWithAttributedString(new AttributedString(text))

  const wide = framesetter.suggestFrameSizeWithConstraints(0, 0, null, Infinity, Infinity)

  t.deepStrictEqual(wide.fitRange, { location: 0, length: text.length })

  const narrow = framesetter.suggestFrameSizeWithConstraints(0, 0, null, 60, Infinity)

  t.ok(narrow.result.width <= 60, 'within the width')
  t.ok(narrow.result.height > wide.result.height, 'wraps onto more lines')

  const short = framesetter.suggestFrameSizeWithConstraints(0, 0, null, 60, wide.result.height)

  t.ok(short.fitRange.length < text.length, 'leaves out what does not fit')

  const part = framesetter.suggestFrameSizeWithConstraints(4, 5, null, Infinity, Infinity)

  t.deepStrictEqual(part.fitRange, { location: 4, length: 5 })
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

    t.strictEqual(range.location, location)

    location += range.length
  }

  t.strictEqual(location, text.length, 'every character is on a line')
  t.deepStrictEqual(frame.getVisibleStringRange(), { location: 0, length: text.length })

  const short = framesetter.createFrame(0, 0, rect(60, lines.length), null)

  t.ok(short.getVisibleStringRange().length < text.length, 'shows only what fits')
})

test('arguments of the wrong type throw', (t) => {
  const string = new AttributedString(text)
  const framesetter = Framesetter.createWithAttributedString(string)

  t.throws(() => new Framesetter(), TypeError)
  t.throws(() => Framesetter.createWithAttributedString(rect(10, 10)), TypeError)
  t.throws(() => framesetter.createFrame(0, 0, string, null), TypeError)
  t.throws(() => framesetter.createFrame(0, 0, rect(10, 10), {}), TypeError)
  t.throws(
    () => framesetter.suggestFrameSizeWithConstraints(0, 0, {}, Infinity, Infinity),
    TypeError
  )
})
