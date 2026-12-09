import { tag, handle, Handle } from 'bare-foundation-registry'
import CoreTextLine = require('./line')

/** Text laid out in a shape, as a `CTFrameRef`. */
interface CoreTextFrame {
  /** `CTFrameGetLines`. */
  getLines(): CoreTextLine[]

  /** `CTFrameGetVisibleStringRange`. The range of characters that fit in the frame. */
  getVisibleStringRange(): { location: number; length: number }

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class CoreTextFrame {
  protected constructor()
}

export = CoreTextFrame
