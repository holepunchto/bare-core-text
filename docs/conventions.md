# Conventions

Each API maps to one Core Text function, under the same name, and does not combine calls or invent names. Core Text is a C API, so this document describes how this module turns its types and functions into JavaScript classes and methods.

## Classes

A type that Core Text hands out as a reference is a class. The class is named after the type without the `CT` prefix and the `Ref` suffix, so `CTFramesetterRef` is `Framesetter` and `CTLineRef` is `Line`.

```js
const { Framesetter, Frame, Line } = require('bare-core-text')
```

You never retain or release an object. An object stays alive while its wrapper does, or while Core Text or another addon holds it. A function that creates an object gives you its wrapper, and the object is freed once nothing holds it.

An object has one wrapper, so reading the same object twice gives the same wrapper. The lines of a frame are the same wrappers each time you get them, while each call to `createFrame` makes a new frame. An object can be passed to any addon that uses `bare-foundation-registry`.

## Functions

A function named after the type of its first argument belongs to the class of that type. It is a method of that class, named after the rest of the function name with its first letter in lower case. It takes the other arguments in the same order. So `CTFramesetterCreateFrame(framesetter, stringRange, path, frameAttributes)` is `framesetter.createFrame(location, length, path, frameAttributes)`.

```js
// CTFrameGetLines
frame.getLines()

// CTLineGetStringRange
line.getStringRange()
```

A function that returns a new object without taking one is a static method of the class of the type it returns, named in the same way.

```js
// CTFramesetterCreateWithAttributedString
const framesetter = Framesetter.createWithAttributedString(string)
```

A getter is a method, not a property, as Core Text has no properties. It keeps `Get` in its name.

Core Text has no initializers, so a class throws a `TypeError` when constructed.

```js
new Framesetter() // throws
```

A struct argument is flattened into its fields, in order. A `CFRange` is `location` and `length`, and a `CGSize` is `width` and `height`.

```js
// CTFramesetterCreateFrame(framesetter, CFRangeMake(0, 0), path, NULL)
framesetter.createFrame(0, 0, path, null)
```

Every argument is given, as C has none that can be left out. Where Core Text takes `NULL`, the argument is `null`. Only `null` stands for `NULL`, so `undefined` throws. The object a method is called on is never `null`.

An out parameter is not an argument. The method always fills it in, even where C would take `NULL` for it. A function with out parameters returns an object keyed by their names, with what the function returns, if anything, as `result`. Where the return value only says whether the out parameters were filled, the object holds the out parameters alone, and the function returns `null` instead when it fails.

```js
// CTFramesetterSuggestFrameSizeWithConstraints(framesetter, range, NULL, size, &fitRange)
const { result, fitRange } = framesetter.suggestFrameSizeWithConstraints(0, 0, null, 120, Infinity)
```

A name keeps Core Text's casing, acronyms included.

## Errors

An argument of the wrong type throws a `TypeError` before Core Text is called. That includes an object of the wrong type, a number that is not an integer where Core Text takes a `CFIndex`, and `null` where Core Text does not take `NULL`.

```js
Framesetter.createWithAttributedString('Hello') // throws
```

The values in a dictionary are not checked against their keys, as Core Text decides what each key takes. A value of the wrong type for its key reaches Core Text, which then stops the process. So a frame attribute must have the type that the next section gives for it.

This module does not check ranges. A range that does not lie within the string fits nothing, even one that starts inside the string and runs past its end. Its fit range is `{ location: 0, length: 0 }`, and `createFrame` returns `null` for it. Never pass a negative location or length, as Core Text gives no meaningful result for one.

## Values

A number is a JavaScript number. In a size, such as the constraints that `suggestFrameSizeWithConstraints` takes and the size it returns, `CGFLOAT_MAX`, which Core Text reads as no limit, is `Infinity`. Numbers are otherwise not range-checked, so `NaN` reaches Core Text unchanged. A `CFArrayRef` is an array.

Other values cross like this:

- `NULL` is `null`, as an argument and as a return value.
- A struct that Core Text returns, such as a `CFRange` or a `CGSize`, is a plain object with the same field names.
- A range or an index into a string is in UTF-16 code units, as a JavaScript string index is. A `length` of 0 runs to the end of the string.
- A `CFAttributedStringRef` is an `AttributedString` of `bare-foundation`, and a `CGPathRef` is a `Path` of `bare-core-graphics`.

```js
const { AttributedString } = require('bare-foundation')
const { Path } = require('bare-core-graphics')

const framesetter = Framesetter.createWithAttributedString(new AttributedString('Hello'))

const path = Path.createWithRect(0, 0, 120, 1000, null)

const frame = framesetter.createFrame(0, 0, path, null)
```

A `CFDictionaryRef` of attributes, such as the frame attributes of `createFrame`, is a plain object with string keys. Its values cross like this:

- A number is a `CFNumber`, and a boolean a `CFBoolean`.
- A string is a `CFString`, and a `URL` a `CFURL`.
- An array is a `CFArray`, and a plain object a `CFDictionary`.
- A wrapper from any addon that uses `bare-foundation-registry` is its object.
- `null` is `kCFNull`, which is not `NULL`.

Any other value throws a `TypeError`. Each frame attribute takes one type:

- `FrameProgressionAttributeName` takes a number from `FrameProgression`.
- `FramePathFillRuleAttributeName` takes a number from `FramePathFillRule`.
- `FramePathWidthAttributeName` takes a number.
- `FrameClippingPathsAttributeName` takes an array of clipping paths. Each is a `Path`, or a dictionary that holds one under `FramePathClippingPathAttributeName`. Such a dictionary can also hold `FramePathFillRuleAttributeName` and `FramePathWidthAttributeName`, which then apply to its clipping path.
- `FramePathClippingPathAttributeName` takes a `Path`. At the top level, it adds one more clipping path.

A clipping path takes its area out of the frame, so no text goes where it covers.

```js
const {
  FrameClippingPathsAttributeName,
  FrameProgression,
  FrameProgressionAttributeName
} = require('bare-core-text')

framesetter.createFrame(0, 0, path, {
  [FrameProgressionAttributeName]: FrameProgression.RightToLeft,
  [FrameClippingPathsAttributeName]: [Path.createWithEllipseInRect(0, 0, 40, 40, null)]
})
```

## Constants

A constant is exported by the module, named without its `kCT` prefix. So `kCTFrameProgressionAttributeName` is `FrameProgressionAttributeName`. Its value is the string that Core Text gives it.

The values of an enum are grouped under the enum, named without its `CT` prefix. A value is named as Swift imports it, with its first letter in upper case. Swift drops the prefix that all values of the enum share, so `kCTFrameProgressionRightToLeft` is `FrameProgression.RightToLeft`, and `kCTFramePathFillEvenOdd` is `FramePathFillRule.EvenOdd`.

```js
const { FrameProgression } = require('bare-core-text')

FrameProgression.RightToLeft
```
