const binding = require('../binding')
const registry = require('bare-foundation-registry')
const wrap = require('./wrap')
const { WRAP } = wrap
const CoreTextLine = require('./line')

module.exports = exports = class CoreTextFrame {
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
    throw new TypeError('Frame cannot be constructed')
  }

  // `CTFrameGetLines`.
  getLines() {
    return binding.frameGetLines(this._tag).map((tag) => wrap(CoreTextLine, tag))
  }

  // `CTFrameGetVisibleStringRange`.
  getVisibleStringRange() {
    return binding.frameGetVisibleStringRange(this._tag)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: CoreTextFrame }
    }
  }
}
