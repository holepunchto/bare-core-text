const binding = require('../binding')
const registry = require('bare-foundation-registry')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const { WRAP } = wrap
const CoreTextFrame = require('./frame')

module.exports = exports = class CoreTextFramesetter {
  constructor(...args) {
    const tag = args[0] === WRAP ? args[1] : null

    this._tag = tag === null ? this._init(...args) : tag

    this._token = binding.claim(this._tag, this)
  }

  get [registry.tag]() {
    return this._tag
  }

  get [registry.handle]() {
    return binding.handle(this._tag)
  }

  _init() {
    throw new TypeError('Framesetter cannot be constructed')
  }

  // `CTFramesetterCreateWithAttributedString`.
  static createWithAttributedString(attrString) {
    return wrap(
      CoreTextFramesetter,
      binding.framesetterCreateWithAttributedString(adopt(attrString))
    )
  }

  // `CTFramesetterSuggestFrameSizeWithConstraints`.
  suggestFrameSizeWithConstraints(location, length, frameAttributes, width, height) {
    return binding.framesetterSuggestFrameSizeWithConstraints(
      this._tag,
      location,
      length,
      registry.toNullableDictionary(binding, frameAttributes, 'frameAttributes'),
      width,
      height
    )
  }

  // `CTFramesetterCreateFrame`.
  createFrame(location, length, path, frameAttributes) {
    return wrap(
      CoreTextFrame,
      binding.framesetterCreateFrame(
        this._tag,
        location,
        length,
        adopt(path),
        registry.toNullableDictionary(binding, frameAttributes, 'frameAttributes')
      )
    )
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: CoreTextFramesetter }
    }
  }
}
