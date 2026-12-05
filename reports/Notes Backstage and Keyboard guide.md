# MagicNotes: Backstage + a stock-identical custom keyboard

Blueprint for two features in `MagicNotes/`: a hidden **Backstage** screen, and a system-wide
**Keyboard** (an iOS keyboard app-extension that looks exactly like the stock iOS 26 keyboard and
feeds the peek from *any* app). This guide is the research layer; it precedes implementation.

Companion to [`Apple Notes replica guide.md`](Apple%20Notes%20replica%20guide.md). Topic notes:
[keyboard design thematics](../research_notes/Notes%20Backstage%20and%20Keyboard%20guide/keyboard_design_thematics.md)
· [extension constraints & channels](../research_notes/Notes%20Backstage%20and%20Keyboard%20guide/extension_constraints_channels.md)
· [open source & reuse](../research_notes/Notes%20Backstage%20and%20Keyboard%20guide/open_source_and_reuse.md).

> Status of the hard numbers: **lower than the Notes guide's.** There are no published pixel metrics,
> hex values or point sizes for the iOS 26 keyboard — Apple barely showed it at WWDC25, and the
> community has none. The exact spec has to be **read from the iOS 26 runtime / measured on the test
> iPhone 12 (26.6.2)**, exactly as the Notes tokens were read from `NotesUI`. Treat everything about
> keyboard *appearance* below as the method, not the final values.

## The two features, and how they relate to the rig

| | Backstage | Keyboard |
|---|---|---|
| What | Behind-the-scenes menu inside Notes | A real iOS keyboard, installed device-wide |
| Reached by | Hidden **two-finger long-press** on Folders | Added in Settings › Keyboards, then used in any app |
| Purpose | Status, secret-control timings, keyboard setup/arm | Capture keystrokes in **any** app → peek |
| Precedent | Calculator's `Backstage/` (hold-Backspace) | New; the calculator's `Keyboard/` is Air-Lock HID, **unrelated** |

The magic payoff: today the Notes peek only works while Notes is in front. A device-wide keyboard
extends the peek to **Messages, Safari, any app** — the spectator types anywhere and you still read
it. Backstage is where you set that keyboard up and arm it.

## Part 1 — Backstage (the easy half)

Direct port of the calculator's pattern (`BackstageRoute` enum + `.destination`, pushed on the root
`NavigationStack`; `SecretGestureSettings` + `SecretControlsView`; cleared on background so the
app-switcher snapshot never shows it; haptic on open). MagicNotes already has its own
`NavigationStack` in `Lists/RootView.swift` — Backstage pushes onto it.

**The gesture.** Must be something a spectator browsing or typing never does, and must not collide
with Notes' real gestures: single-finger swipe actions on rows, context-menu long-press on rows,
text selection and the editor's three-finger undo/redo. **Two-finger long-press on the Folders
screen** clears all of those: no single-finger conflict, and the Folders screen has no two-finger
gesture of its own. Duration configurable (`SecretGestureSettings`, default ~2 s), haptic on fire.
Attach it to the Folders list background via a `UILongPressGestureRecognizer`
(`numberOfTouchesRequired = 2`) — SwiftUI's `LongPressGesture` can't require two touches, so wrap a
recognizer (a small `UIViewRepresentable` or `.simultaneousGesture` won't express two-finger count).

**Surprise areas for Backstage:** (1) the snapshot — mirror the calculator's `scenePhase ==
.background` clear so Backstage never appears in the app switcher or the next launch image; (2) the
gesture must not swallow row taps — a long-press recognizer with `numberOfTouchesRequired = 2` runs
alongside the list without stealing single-finger events; (3) keep the Backstage entry out of any
on-screen affordance (no button) — gesture only.

## Part 2 — Keyboard (the hard half)

A keyboard app-extension: a second target in `project.yml`, principal class a
`UIInputViewController` subclass, extension point `com.apple.keyboard-service`. Enabled by the user
in Settings › General › Keyboard › Keyboards › Add New Keyboard, then **Allow Full Access**. It
**cannot be installed or enabled programmatically** — so Backstage › Keyboard is a *setup + status +
arm* screen (mirroring Air Lock's one-time setup), not an installer.

### Build it ourselves; don't take a dependency

The obvious candidate, **KeyboardKit**, is the wrong fit here (details in the OSS note):

- Despite the "open-source" marketing, its actual `LICENSE` is a **proprietary closed-source**
  license (Kankoda AB); it ships as **prebuilt binary** frameworks; and the features that make it
  look native across locales/callouts are **paid Pro**, licensed only to *named* apps. A magic prop
  we fully control shouldn't depend on a binary blob with per-app licensing.
- We need exactly **one** keyboard (English QWERTY) that matches stock **pixel-for-pixel** and
  secretly broadcasts. KeyboardKit's value (75 locales, autocomplete, emoji) is irrelevant; its
  constraint (binary, can't be forked to match iOS 26 precisely, can't embed our capture) is fatal.

So: **scratch-built UIKit keyboard**, using assets we already have and MIT references for layout
logic only. We already ship working **Liquid Glass** in `MagicNotes/Editor/KeyboardBar.swift`
(`UIVisualEffectView(effect: UIGlassEffect())`) and a working **Link stack**
(`Link/BlePeripheral.swift`, `LanServer.swift`, `LocalLink.swift`) — both reusable. MIT references
to read (not depend on): **Slidden** (full QWERTY on `UIInputViewController`, but iOS 8-era — logic
only) and **KeyboardExtensionKit** (MIT, thin SwiftUI-in-`UIInputViewController` harness).

### The design target (iOS 26 keyboard)

What's known (see design note for evidence): iOS 26 **unified key color** — system keys (shift,
delete, 123, globe, return) now share the input keys' color rather than the old darker gray; the
**primary/return key uses an icon**, not "return"/"Go" text; **input key glyphs are a bolder weight**
(KeyboardKit found `.regular` too thin *and* too thick — the native weight sits between); keys are
rounder/translucent under Liquid Glass; and **key heights/insets vary by locale, orientation and
device** (partly beta glitches). Required by Apple: the **globe / next-keyboard key**, shown when
`needsInputModeSwitchKey == true`, calling `advanceToNextInputMode()`.

No published metrics exist. Get them the way the Notes tokens were gotten: screenshot the real
keyboard on the iPhone 12 (26.6.2) at 1× and measure, and/or read the keyboard layout in the iOS 26
Simulator runtime. Capture: key width/height per row, row gaps, side insets, bottom row layout,
corner radius, letter font (SF Pro, size + weight), shift/delete/globe/123/return glyphs and sizes,
light/dark colors, pressed/popup styling, the key-pop preview, and long-press accent popovers.

### Capture → the channel ladder

Requirement: **while the keyboard is on-screen and in use, send over the fastest ready channel —
BLE → Wi-Fi → internet — always, with internet as the guaranteed backstop.** Durability is the
peek's job: once a frame leaves the device, UnityOS persists it, so the extension dying on
app-switch is acceptable. Capture via `textDocumentProxy` (`documentContextBeforeInput` +
per-key input) so we broadcast the full field text, same `NoteEvent` shape as today. Reuse the
vendored `Link/` + `EventUploader`.

**But respect the memory ceiling (the biggest surprise — see below).** A *bare* keyboard already
measured ~63 MB against a ~60 MB jetsam ceiling. Stacking BLE + a Wi-Fi listener + networking +
a glass QWERTY in one extension is a real risk of silent kills. Plan: internet POST is nearly free
and always on; add BLE, then Wi-Fi, **measuring `phys_footprint` at each step**, and be ready to
drop BLE/Wi-Fi *from the extension* if we cross ~55 MB. The in-Notes peek keeps all three channels
(the app isn't memory-capped), so we never lose the offline path there.

## Surprise areas (the ones that will bite)

1. **~60 MB jetsam ceiling, silent.** No crash log, no signal — iOS just switches back to the
   previous keyboard. A fresh keyboard already sits at ~63 MB in one report. Mitigations: memory-map
   any word data (`Data(contentsOf:options:.mappedIfSafe)`), **empty the view in `deinit`** (deferred
   one runloop turn — *not* `viewWillDisappear`), one serial warm-up queue, dispose `AudioServices`
   sound IDs explicitly. Compile a `phys_footprint` overlay into debug builds.
2. **Full Access is user-granted and scary.** Without it: **no network, no App-Group writes
   (silently fail), no system pasteboard.** iOS shows "a genuinely frightening warning" and most
   users decline — but *we* are the user here, so we grant it once. Still: App-Group writes aren't
   guaranteed even then on older reports; mirror settings into both shared + local defaults with
   timestamps, newest wins.
3. **Wi-Fi permission may not reach the extension.** Local-network access gates Bonjour/`NWListener`
   and **can't be prompted from an extension**; the grant is per-bundle-id. Pre-grant from the
   MagicNotes app, then verify on device whether it propagates. If not, BLE + internet carry it.
   `NWListener` reports `.ready` even when denied — run a browser alongside to detect the real state.
4. **BLE handshake vs lifecycle.** The extension can advertise while alive, but UnityOS must
   discover → connect → subscribe (seconds), and the extension is rebuilt per host app, re-running
   the handshake each time. Viable mid-session, not instant on the first keystroke. (The HID "can't
   be a BLE keyboard since iOS 14" claim is about HID profiles — irrelevant; our peek is a custom
   GATT service the calculator already runs.)
5. **Controller-per-host-app, views retained.** iOS builds a new `UIInputViewController` per host app
   and keeps old views → memory creep. Tear views down in `deinit`.
6. **Haptics/sounds are free, but tricky.** `UIImpactFeedbackGenerator` and
   `AudioServicesPlaySystemSound` need no Full Access. The *stock key-click sound* needs
   `UIInputViewAudioFeedback` + `enablesInputClicksWhenVisible` + `playInputClick()`. For parity the
   keyboard should click.
7. **Autocorrect / predictive bar.** The stock keyboard has the suggestion strip. Full parity means
   drawing it; faking it (no real suggestions) risks looking off. Decide scope — a static/again
   bar may be enough, or omit if the target apps hide it.
8. **Signing & entitlements.** New bundle id `com.rahulbhatt.MagicNotes.Keyboard`, App Group
   `group.com.rahulbhatt.MagicNotes` on **both** targets (entitlements files in `project.yml`),
   personal team `3F753GDA4W` (MagicNotes is **not** FnH). Automatic signing + `-allowProvisioningUpdates`
   (already in `run-on-device.sh`) registers the group and the extension profile. `run-on-device.sh`
   needs no change — the extension ships embedded in the `.app`.
9. **The ethics line is already drawn by the rig.** A full-access device-wide keyboard that
   transmits keystrokes is, literally, a keylogger. Keep it a *performance* tool exactly as the
   calculator keeps "capture off": default **disarmed**, armed only from Backstage, and documented
   under the same "own device + consenting spectator" ground rules in the magicians' guide.

## Build order

1. **Backstage** in MagicNotes (route, menu, `SecretGestureSettings`/`SecretControlsView`,
   two-finger-long-press on Folders, clear-on-background, haptic, link/sync status footer). Self-
   contained, testable alone.
2. **Measure the stock keyboard** on the iPhone 12 (26.6.2) → fill the design note with real metrics.
3. **Keyboard extension target** + App Group entitlements on both targets; a bare keyboard that types
   and shows the globe key; confirm Full Access + App-Group round-trip; baseline `phys_footprint`.
4. **Stock-identical UI** (the bulk): QWERTY + 123/#+= planes, shift/caps, delete, return icon,
   key-pop, long-press accents, light/dark, portrait, Liquid Glass, click sound.
5. **Channel-ladder capture**: `textDocumentProxy` → vendored `Link/` + internet, arm-gated; the
   Backstage › Keyboard setup/status/arm screen. Measure memory as each channel is added.
6. **Docs**: `docs/magicians-guide.md` (new gesture + "capture in any app", internet-always caveat)
   and MagicNotes `README`.

## On-device verification checklist (iPhone 12, iOS 26.6.2)

- Stock keyboard metrics/colors/weights captured and matched · globe key present and switching ·
  Full Access grant enables network + App-Group writes · **does local-network permission reach the
  extension's bundle?** · BLE subscribe latency per session acceptable · `phys_footprint` stays under
  ~55 MB with all enabled channels · key-click sound + haptics fire · no Backstage in the app switcher.

## Sources

- KeyboardKit — repo & license: [github.com/keyboardkit/keyboardkit](https://github.com/keyboardkit/keyboardkit) · [LICENSE](https://github.com/KeyboardKit/KeyboardKit/blob/main/LICENSE) · Liquid Glass post: [keyboardkit.com/blog/2025/07/28](https://keyboardkit.com/blog/2025/07/28/custom-ios-keyboard-extensions-and-liquid-glass)
- iOS 26 keyboard design: [Mac Observer](https://www.macobserver.com/news/iphone-keyboard-looks-different-across-apps-in-ios-26-and-that-is-on-purpose/) · [Medium critique](https://medium.com/design-bootcamp/ios-26-keyboard-redesign-when-done-turns-into-wait-where-did-it-go-ab382d59821b)
- Extension constraints: [DEV — three hard constraints](https://dev.to/tbds_2dadf2b626f315902eae/the-three-hard-constraints-of-an-ios-keyboard-extension-46af) · [Fleksy — limitations](https://fleksy.com/blog/limitations-of-custom-keyboards-on-ios)
- Local network permission: [Apple forums 766133](https://developer.apple.com/forums/thread/766133) · [nonstrict.eu](https://nonstrict.eu/blog/2024/request-and-check-for-local-network-permission/) · [WWDC20 10110](https://developer.apple.com/videos/play/wwdc2020/10110/)
- Required globe key: [Apple — advanceToNextInputMode()](https://developer.apple.com/documentation/uikit/uiinputviewcontroller/advancetonextinputmode().md) · [Apple — Custom Keyboard guide](https://developer.apple.com/library/mac/documentation/general/Conceptual/ExtensibilityPG/CustomKeyboard.html)
- OSS references: [Slidden (MIT)](https://github.com/yippeeapp/slidden) · [KeyboardExtensionKit (MIT)](https://github.com/kyome22/keyboardextensionkit)
