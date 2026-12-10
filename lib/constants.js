const binding = require('../binding')

exports.FrameProgressionAttributeName = binding.FRAME_PROGRESSION_ATTRIBUTE_NAME
exports.FramePathFillRuleAttributeName = binding.FRAME_PATH_FILL_RULE_ATTRIBUTE_NAME
exports.FramePathWidthAttributeName = binding.FRAME_PATH_WIDTH_ATTRIBUTE_NAME
exports.FrameClippingPathsAttributeName = binding.FRAME_CLIPPING_PATHS_ATTRIBUTE_NAME
exports.FramePathClippingPathAttributeName = binding.FRAME_PATH_CLIPPING_PATH_ATTRIBUTE_NAME

exports.FrameProgression = {
  TopToBottom: binding.FRAME_PROGRESSION_TOP_TO_BOTTOM,
  RightToLeft: binding.FRAME_PROGRESSION_RIGHT_TO_LEFT,
  LeftToRight: binding.FRAME_PROGRESSION_LEFT_TO_RIGHT
}

exports.FramePathFillRule = {
  EvenOdd: binding.FRAME_PATH_FILL_RULE_EVEN_ODD,
  WindingNumber: binding.FRAME_PATH_FILL_RULE_WINDING_NUMBER
}
