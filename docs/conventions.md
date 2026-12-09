# Conventions

Each API maps to one Core Text function, under the same name, and does not combine calls or invent names. Core Text is a C API, so this document describes how its types and functions are translated to JavaScript classes and methods, and where they diverge.

## Classes

A type that Core Text hands out as a reference is a class, named without the `CT` prefix and the `Ref` suffix, so `CTFramesetterRef` is `Framesetter` and `CTLineRef` is `Line`.

```js
const { Framesetter, Frame, Line } = require('bare-core-text')
```

An object lives as long as its wrapper, or as long as Core Text holds it, so nothing that manages memory is exposed. There is no `CFRetain` or `CFRelease`, and a function that creates an object hands over its wrapper.

An object can be passed to any addon that uses `bare-foundation-registry`.

## Functions

A function that is named after a type and takes an object of it first is a method of that class. The method is named after the rest of the function name, with its first letter in lower case, and takes the other arguments in the same order. So `CTFramesetterCreateFrame(framesetter, range, path, attributes)` is `framesetter.createFrame()`.

```js
// CTFrameGetLines
frame.getLines()

// CTLineGetStringRange
line.getStringRange()
```

A function that is named after a type and returns a new object of it without taking one is a static method of that class, named in the same way.

```js
// CTFramesetterCreateWithAttributedString
const framesetter = Framesetter.createWithAttributedString(string)
```

A function that gets a value stays a method, as Core Text has no properties, and it keeps its `Get`.

Core Text has no initializers, so a class throws a `TypeError` when constructed.

```js
new Framesetter() // throws
```

A struct argument is flattened into its fields. A `CFRange` is `location` and `length`, and a `CGSize` is `width` and `height`.

```js
// CTFramesetterCreateFrame(framesetter, CFRangeMake(0, 0), path, NULL)
framesetter.createFrame(0, 0, path, null)
```

Every argument is given, as C has none that can be left out. Where Core Text takes `NULL`, the argument is `null`.

A function with out parameters returns an object keyed by their names, with what the function returns as `result`.

```js
// CTFramesetterSuggestFrameSizeWithConstraints
const { result, fitRange } = framesetter.suggestFrameSizeWithConstraints(0, 0, null, 120, Infinity)
```

An argument of the wrong type throws a `TypeError` before Core Text is called. That includes an object of the wrong type, and `null` where Core Text does not take `NULL`.

```js
Framesetter.createWithAttributedString('Hello') // throws
```

## Values

A number is a JavaScript number, and a `CFArrayRef` is an array.

Other values cross like this:

- `NULL` is `null`, both ways.
- A struct that Core Text returns, such as a `CFRange` or a `CGSize`, is a plain object with the same field names.
- A range or an index into a string is in UTF-16 code units, as a JavaScript string index is.

A function that takes an object also takes the wrapper of the same object from another addon that uses `bare-foundation-registry`. So a `CFAttributedStringRef` is an attributed string from `bare-foundation`, which binds `NSAttributedString`.

```js
const { AttributedString } = require('bare-foundation')

const framesetter = Framesetter.createWithAttributedString(new AttributedString('Hello'))
```

A name keeps Core Text's casing, acronyms included.

## Divergences

Some parts of Core Text are bound differently:

- A `CGPathRef` is not wrapped, so a function that takes one takes a bezier path from another addon, such as `BezierPath` of `bare-app-kit` or `bare-ui-kit`, and uses its `CGPath`.
- Frame attributes are not bound, so `frameAttributes` is always `null`.
