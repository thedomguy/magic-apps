# Keyboard design thematics (iOS 26)

Goal: make the extension's keyboard indistinguishable from the stock iOS 26 keyboard. This note
records what's publicly known and — importantly — what is **not**, plus how to capture the real spec.

## The honest state of the metrics

There is **no published pixel/colour/point spec** for the iOS 26 keyboard. Apple deliberately barely
showed it at WWDC25 (KeyboardKit's author: it "could only be glimpsed for a short second"). Unlike
the Notes replica (whose tokens were read from `NotesUI`/`NotesEditor` in the Simulator runtime), the
keyboard isn't a public framework whose tokens you can read. So the spec must be **measured**:

- Screenshot the real keyboard on the test iPhone 12 (iOS 26.6.2) at native scale, light and dark,
  portrait, in a neutral app. Measure in points (÷ device scale).
- Cross-check against the iOS 26 Simulator keyboard for the same device class.
- Capture every state: letters plane, `123` plane, `#+=` plane, shift-off/shift-on/caps-lock,
  the key-pop preview, and long-press accent popovers.

## What iOS 26 changed (sourced, qualitative)

From KeyboardKit's iOS 26 write-up (betas) and press:

- **Unified key colour.** "system and input keys now have the same color." The pre-26 split (darker
  function keys vs lighter letter keys) is gone; shift/delete/123/globe/return read closer to the
  letter keys. No hex values given — measure.
- **Primary key uses an icon.** "the primary key uses new icons instead of text" — the return/Go/
  Search key shows a glyph rather than a word in the redesign.
- **Bolder input glyphs.** "native input keys have a bolder font weight in iOS 26"; KeyboardKit's
  `.light` looked too thin and `.regular` "too thick" — native sits **between light and regular**.
  Measure the real weight; likely a specific SF Pro weight (e.g. medium) at the letter size.
- **Liquid Glass / rounder, translucent keys.** Keys are rounder and take on the translucent
  Liquid-Glass treatment; the typing surface "float[s]" over content in redesigned apps.
- **Layout varies.** "key heights and insets differ between languages, screen orientations, and
  device types" in the betas — treat as: there isn't one universal metric; lock to **English,
  portrait, iPhone-12 class** and match that exactly. Some of this was beta glitchiness.
- **Two keyboards coexist.** Apps not rebuilt for iOS 26 show a legacy keyboard; rebuilt apps show
  the new one (Mac Observer). We target the **new** look (our deployment target is iOS 26).
- **"Done"/dismiss affordance changed** in some contexts (a checkmark-style close). Not our concern
  unless we draw an accessory bar.

## Mandatory behaviours (Apple)

- **Next-keyboard (globe) key** is the one feature every custom keyboard must provide. Show it when
  `self.needsInputModeSwitchKey == true` (it can be `false`, e.g. where the system supplies its own
  globe), and call `advanceToNextInputMode()` on tap. Long-press can present the input-mode list.
- **Key-click sound** for parity: adopt `UIInputViewAudioFeedback`, set
  `enablesInputClicksWhenVisible = true`, call `UIDevice.current.playInputClick()` on key down.
- Autocapitalization, shift-after-period, caps-lock on shift double-tap, delete auto-repeat on hold,
  long-press accent popovers, `.` long-press for domains in URL fields — all hand-built.

## The checklist of values to capture on device

Per row: key width, key height, inter-key gap, row-to-row gap, outer side inset, top inset, bottom
(space) row layout and height. Globally: corner radius, key fill colour (light/dark, normal +
function), key glyph colour, pressed-state fill, shadow, popup/key-pop geometry and font, letter
font family/size/weight, shift/delete/globe/123/return symbol names and point sizes, spacebar label
("space") font, and the keyboard's total height in portrait.

## Sources

- [keyboardkit.com/blog/2025/07/28 — Custom keyboards and Liquid Glass](https://keyboardkit.com/blog/2025/07/28/custom-ios-keyboard-extensions-and-liquid-glass)
- [Mac Observer — keyboard looks different across apps on purpose](https://www.macobserver.com/news/iphone-keyboard-looks-different-across-apps-in-ios-26-and-that-is-on-purpose/)
- [Medium — iOS 26 keyboard redesign critique](https://medium.com/design-bootcamp/ios-26-keyboard-redesign-when-done-turns-into-wait-where-did-it-go-ab382d59821b)
- [Apple — advanceToNextInputMode()](https://developer.apple.com/documentation/uikit/uiinputviewcontroller/advancetonextinputmode().md)
- [Apple — Custom Keyboard (Extensibility guide)](https://developer.apple.com/library/mac/documentation/general/Conceptual/ExtensibilityPG/CustomKeyboard.html)
