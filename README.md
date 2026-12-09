# bare-core-text

Core Text for Bare. Use it to lay out text and find out how much room it needs, for example to size a label before laying out a view.

Each API maps to one Core Text API under the same name, as [`docs/conventions.md`](docs/conventions.md) describes.

```
npm i bare-core-text
```

## Usage

```js
const { AttributedString } = require('bare-foundation')
const { BezierPath } = require('bare-app-kit')
const { Framesetter } = require('bare-core-text')

const text = new AttributedString('The quick brown fox jumps over the lazy dog')

const framesetter = Framesetter.createWithAttributedString(text)

// CTFramesetterSuggestFrameSizeWithConstraints
const { result, fitRange } = framesetter.suggestFrameSizeWithConstraints(0, 0, null, 120, Infinity)

// CTFramesetterCreateFrame
const frame = framesetter.createFrame(0, 0, BezierPath.bezierPathWithRect(0, 0, 120, 1000), null)

frame.getLines().length
```

## License

Apache-2.0
