const binding = require('../binding')

// Passed to a constructor in place of its arguments, so that it wraps an
// object that already exists.
const WRAP = Symbol('bare.core-text.wrap')

module.exports = exports = function wrap(Class, tag) {
  if (tag === null) return null

  return binding.wrapper(tag) || new Class(WRAP, tag)
}

exports.WRAP = WRAP
