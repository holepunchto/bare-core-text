import { tag, handle, Handle } from 'bare-foundation-registry'

/** One line of laid out text, as a `CTLineRef`. */
interface CoreTextLine {
  /** `CTLineGetStringRange`. The range of characters in the line. */
  getStringRange(): { location: number; length: number }

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class CoreTextLine {
  protected constructor()
}

export = CoreTextLine
