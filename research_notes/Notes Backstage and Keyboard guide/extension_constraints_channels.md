# Keyboard extension: sandbox constraints & the channel ladder

The platform facts that constrain what the keyboard can do, and how they bear on broadcasting over
BLE → Wi-Fi → internet. Figures are from developer measurements, not Apple docs — verify on device.

## Memory: a ~60 MB silent ceiling

- Ceiling ≈ **60 MB of `phys_footprint`** (dirty + compressed pages). Crossing it → **jetsam kills
  the extension with no crash log, no signal**; iOS switches the user back to the previous keyboard.
  The exact point depends on whole-device pressure, so kills are intermittent.
- Measured reality from one shipping keyboard: a **fresh keyboard already hit ~63 MB**; cold process
  ~10 MB; ~3 MB per 50-key styled layout per controller cycle; ~0.5 MB per extra thread. **This is
  the single biggest risk** to stacking BLE + Wi-Fi + networking + a glass QWERTY in one process.
- Read it yourself: `task_info(mach_task_self_, TASK_VM_INFO, …)` → `phys_footprint`, ÷1024 ÷1024.
  Unified logging (`Logger`) survives the kill and keeps the last reading.
- Mitigations that work:
  - **Memory-map** large data (`Data(contentsOf: url, options: [.mappedIfSafe])`) — "mapped files are
    nearly free; dirty heap is what's charged." Keep bundled assets tiny (a 111 MB image set crashed
    on device while the simulator hid it).
  - **Empty the view in `deinit`** (deferred one main-queue turn). Doing it in `viewWillDisappear`
    is wrong — it forces a rebuild on every re-show. `UIInputViewController` otherwise retains views
    across host-app cycles.
  - One **serial** warm-up queue (not `DispatchQueue.global()`), guard shared state with `NSLock`.
  - Dispose sounds with `AudioServicesDisposeSystemSoundID` — dropping the reference leaks them.
  - Compile the memory overlay out of release builds.

## Full Access (`RequestsOpenAccess`)

- **Without it:** no network, no location, no system pasteboard, and **App-Group container writes are
  not guaranteed** (they fail *silently* — a setting can revert after relaunch). iOS shows "a
  genuinely frightening warning"; "most users decline." Here the performer is the user and grants it.
- **With it:** outbound network works (this is what makes the internet channel reliable). App-Group
  sharing works but, per field reports, still flaky on some OS versions — so **mirror each write into
  both the shared and the local `UserDefaults`, timestamp it, newest wins.**
- **No permission needed:** `UIImpactFeedbackGenerator` (haptics) and `AudioServicesPlaySystemSound`
  (respects the silent switch, follows ringer volume). Good — parity click + haptics are free.

## Lifecycle

- iOS builds a **new `UIInputViewController` per host app** the keyboard appears in, releases the old
  one, but **keeps its views** (memory creep → tear down in `deinit`).
- A **hidden then re-shown** keyboard **reuses the same controller**.
- The process is only reliably alive **while the keyboard is on-screen**. There is no documented
  background execution for a keyboard extension; assume it can be torn down on app-switch/dismiss.
  → **All broadcasting must complete during the active window.** This is fine given the requirement:
  once a frame is sent, UnityOS persists it.

## The channel ladder, per channel

Requirement: fastest ready channel first — **BLE → Wi-Fi → internet — always**, internet guaranteed.

- **Internet (guaranteed).** Full Access → a plain outbound HTTPS `POST` to `api/events` (reuse
  `EventUploader`/`NoteEvent`; config via the shared `Backend.xcconfig`, linkKey derived from
  `MAGIC_BACKEND_KEY`). Nearly free on memory. Always fires as the backstop.
- **BLE (best-effort).** Reuse `Link/BlePeripheral.swift`: advertise the linkKey-derived GATT service
  while the keyboard is alive. Catch: UnityOS must discover → connect → subscribe (seconds), and the
  per-host-app controller rebuild re-runs the handshake — so BLE streams *within* a sustained session
  but isn't instant on the first keystroke. Bluetooth authorization must be pre-established by the
  container app (an extension can't prompt). The "iOS 14 blocks BLE keyboards" claim is about the
  **HID** profile (Air Lock), not our custom GATT peek — irrelevant here; the calculator already
  advertises this service successfully.
- **Wi-Fi (unknown until tested).** `Link/LanServer.swift` runs an `NWListener` + Bonjour
  `_ulink._tcp` server with UnityOS as client. Blocker: **local-network permission can't be prompted
  from an extension** and the grant is **per bundle id** — pre-grant from the MagicNotes app and then
  **verify on device whether it propagates** to `com.rahulbhatt.MagicNotes.Keyboard`. `NWListener`
  reports `.ready` even when denied, so pair it with a browser to detect the true state. If it
  doesn't bind, drop Wi-Fi from the extension; BLE + internet carry it.

## Offline / network-resilient capture (the stated priority)

The performance worry is **no/flaky network at the venue**, so the design must not depend on
internet. The channel needing **zero infrastructure** is **BLE peer-to-peer** (phone ↔ S24, no
router/hotspot/internet), and it can run **from the extension itself** because the extension is alive
exactly while the keyboard is on screen = while the spectator is typing. So: **BLE is the workhorse;
internet is a bonus channel when present**, not a dependency. This sidesteps the backgrounded-relay
problem entirely (the relay was only needed if broadcasting from a suspended host app).

- **App-switch gap self-heals.** Each host-app switch tears down and rebuilds the extension, so BLE
  re-links (1–3 s rediscovery). Not lost: the Link stack already **replays the last 30 events on each
  new subscription** and UnityOS dedupes by id, so the gap is buffered and flushed on reconnect,
  catching up before the reveal. A ~2 s catch-up is invisible for a read-after-typing peek.
- **Two make-or-break on-device checks (do first):** (1) **Can the Android S24 discover an
  extension-hosted peripheral?** A backgrounded iOS app advertises only in the Apple-only overflow
  area (Android can't read it), but a keyboard extension with its keyboard visible is a
  foreground-active context and *should* advertise normally — prove it on the phone. (2) **Memory:**
  CoreBluetooth + glass QWERTY under ~55 MB of the ~60 MB ceiling.
- **Inherent caveat:** no iOS design makes third-party-app capture both instant *and* 100 % offline —
  the per-app-switch re-link is unavoidable. "Reliable offline with a brief self-healing lag" is the
  platform's best.

## Net recommendation

Build the extension **lean** and **BLE-first** (offline peer-to-peer), with **internet as a bonus**
channel and **Wi-Fi** only if local-network permission binds to the extension and memory allows.
Hold a hard budget (~55 MB with everything on). Because BLE-from-extension works regardless of host,
**de-risk the keyboard + the two checks above before committing the host** (standalone / calculator /
Notes). The in-Notes `NoteBroadcaster` keeps all three channels where the app (uncapped) runs.

## Sources

- [DEV — The three hard constraints of an iOS keyboard extension](https://dev.to/tbds_2dadf2b626f315902eae/the-three-hard-constraints-of-an-ios-keyboard-extension-46af)
- [Fleksy — limitations of custom keyboards on iOS](https://fleksy.com/blog/limitations-of-custom-keyboards-on-ios)
- [Apple forums 766133 — iOS local network permission](https://developer.apple.com/forums/thread/766133)
- [nonstrict.eu — request & check local network permission](https://nonstrict.eu/blog/2024/request-and-check-for-local-network-permission/)
- [Apple — CBPeripheralManager authorization](https://developer.apple.com/documentation/corebluetooth/cbperipheralmanager/authorizationstatus().md)
