# Open source & internal reuse

What to pull in, what to only read, and what we already have in-repo.

## KeyboardKit — do NOT depend on it

The headline candidate, but wrong for a prop we control:

- **License is proprietary, not open source.** The repo's `LICENSE` is a "Closed Source License"
  (Copyright 2016–2026 Kankoda Sweden AB): free to start, but **Pro features require a paid license
  usable only in the apps named in the agreement**; redistribution and reverse-engineering are
  prohibited; "AS IS", no warranty. The README's "free, open-source keyboard engine" wording
  **contradicts its own LICENSE** — the LICENSE governs. (A web-search snippet also mislabels it
  "MIT"; the actual LICENSE file does not.)
- **Binary distribution.** Shipped as **prebuilt binary** targets (KeyboardKit 11.1.6 + plugins,
  zipped with checksums in a `-Binaries` repo), plus a `LicenseKit` dependency. You can't fork it to
  chase exact iOS 26 pixels, and you can't embed our capture into its views.
- **The native parts are Pro.** Free core = a generic layout/callout engine + a "native-looking"
  `KeyboardView`. **Localized layouts, callouts and behaviours are Pro.** We need one English QWERTY
  matched exactly — the free part won't be pixel-stock, and paying to license a binary into a magic
  app is the wrong trade.
- Facts if ever reconsidered: Swift 6.2, iOS 16+, SPM
  `https://github.com/KeyboardKit/KeyboardKit.git`; link to the **app target only** (binary
  framework); subclass `KeyboardInputViewController` (a `UIInputViewController`), configure with
  `KeyboardApp(name:licenseKey:appGroupId:…)`, render `KeyboardView` from
  `viewWillSetupKeyboardView()`. SwiftUI hosted by a UIKit controller. No iOS 26 / Liquid Glass claim
  in README or Package.swift.

## Build from scratch — reference these (MIT), don't vendor

- **Slidden** — `github.com/yippeeapp/slidden`, **MIT**. A full English QWERTY built directly on
  `UIInputViewController`. Ancient (Xcode 6 / iOS 8), so **read it for layout/shift/delete logic**,
  don't use as-is.
- **KeyboardExtensionKit** — `github.com/kyome22/keyboardextensionkit`, **MIT**. A thin, modern
  wrapper that hosts a SwiftUI view inside `UIInputViewController` with a sample app. Useful as a
  pattern for the controller ↔ view boundary if we go SwiftUI; README partly in Japanese.
- **MACustomKeyboard** — MIT but an Obj-C numeric keypad used as an in-app input view, not a QWERTY
  extension. Weak fit; skip.

## What we already have in-repo (reuse directly)

- **Liquid Glass.** `MagicNotes/Editor/KeyboardBar.swift` already uses
  `UIVisualEffectView(effect: UIGlassEffect())` with `.capsule()` corner config — the exact API the
  keys/containers need. Proven in this codebase.
- **The Link stack.** `MagicNotes/Link/{BlePeripheral,LanServer,LocalLink,LinkCrypto,LinkWire}.swift`
  — the same vendored stack as the calculator (BLE GATT peek + Wi-Fi WebSocket + linkKey crypto).
  The extension gets its own copy (shared via the App Group / shared `Backend.xcconfig`), broadcasting
  identical frames; UnityOS dedupes by event id. No protocol change needed for BLE/internet; Wi-Fi
  depends on the permission question (see constraints note).
- **The event path.** `Sync/{NoteEvent,NoteBroadcaster,EventUploader}.swift` — `NoteEvent` and the
  backend POST are reusable verbatim (`app = "notes"`, `type` could be `"keyboard"` to distinguish on
  UnityOS if we want).
- **The Backstage pattern.** `MagicCalculator/MagicCalculator/Backstage/*` + `SecretGestureSettings`
  — the template to port into MagicNotes.

## Decision

Scratch-built UIKit keyboard (one English QWERTY, pixel-matched to iOS 26), reusing our Glass + Link
code, informed by Slidden/KeyboardExtensionKit for layout logic. No third-party keyboard dependency.

## Sources

- [KeyboardKit repo](https://github.com/keyboardkit/keyboardkit) · [LICENSE](https://github.com/KeyboardKit/KeyboardKit/blob/main/LICENSE) · [Package.swift](https://github.com/KeyboardKit/KeyboardKit/blob/main/Package.swift)
- [Slidden (MIT)](https://github.com/yippeeapp/slidden)
- [KeyboardExtensionKit (MIT)](https://github.com/kyome22/keyboardextensionkit)
