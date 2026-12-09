import { tag, handle, Handle, Wrapper } from 'bare-foundation-registry'
import CoreTextFrame = require('./frame')

/** Lays out an attributed string in frames, as a `CTFramesetterRef`. */
interface CoreTextFramesetter {
  /**
   * `CTFramesetterSuggestFrameSizeWithConstraints`. The size that the characters from `location`
   * for `length` need within `width` by `height` points, and the range of them that fits. A
   * `length` of 0 runs to the end of the string. `frameAttributes` is always `null`.
   */
  suggestFrameSizeWithConstraints(
    location: number,
    length: number,
    frameAttributes: null,
    width: number,
    height: number
  ): {
    result: { width: number; height: number }
    fitRange: { location: number; length: number }
  }

  /**
   * `CTFramesetterCreateFrame`. Lay out the characters from `location` for `length` in the shape
   * of `path`, a bezier path from another addon. A `length` of 0 runs to the end of the string.
   * `frameAttributes` is always `null`.
   */
  createFrame(location: number, length: number, path: Wrapper, frameAttributes: null): CoreTextFrame

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class CoreTextFramesetter {
  protected constructor()

  /** `CTFramesetterCreateWithAttributedString`, with an attributed string from another addon. */
  static createWithAttributedString(attrString: Wrapper): CoreTextFramesetter
}

export = CoreTextFramesetter
