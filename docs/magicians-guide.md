# The Magician's Field Guide

One page for the whole rig: what each device does, how they talk, what you hold, what the
spectator sees, and what to do when something goes wrong. Per-app detail lives in
[`MagicCalculator/MAGICIANS_GUIDE.md`](../MagicCalculator/MAGICIANS_GUIDE.md) (profiles, routines)
and [`unity-link.md`](unity-link.md) (protocol).

## The rig at a glance

```
   SPECTATOR'S HANDS                  YOUR POCKET                    OPTIONAL HELPER
 ┌──────────────────┐            ┌────────────────────┐          ┌──────────────────┐
 │  iPhone          │  Bluetooth │  Galaxy S24 Ultra  │          │  Helper's iPhone │
 │  Calculator      │ ─────────▶ │  UnityOS           │          │  (bonded as a    │
 │  or Notes        │  Wi-Fi     │  PEEK: looks like  │          │   Bluetooth      │
 │                  │  Internet  │  a switched-off    │          │   keyboard host) │
 │  (Air Lock) ─────┼────────────┼────────────────────┼─ types ─▶│  code / number   │
 └──────────────────┘            └────────────────────┘          └──────────────────┘
```

| Piece | Role | Who touches it |
| --- | --- | --- |
| **Calculator** (iPhone) | Looks like the stock calculator. Secretly captures what the spectator keys in. Hosts the fake Lock Screen and **Air Lock**. | Spectator (and you, with hidden holds) |
| **Notes** (iPhone) | Looks like iOS 26 Notes. Everything typed is mirrored to the peek as it's typed. | Spectator |
| **UnityOS** (S24) | **Peek**: a black screen that shows what the iPhone is receiving. | You, secretly |
| **Air Lock** (inside the calculator) | Turns the iPhone into a Bluetooth keyboard that types a code or number into a helper's phone. | You, via hidden holds |
| **Backend** | Internet fallback for the peek. | Nobody, during the show |

## How information travels

Every event goes out on **all three channels at once**; UnityOS keeps whichever copy arrives first.
You only need one to be healthy.

```mermaid
graph LR
  A[iPhone app] --> B[Bluetooth LE]
  A --> C[Local Wi-Fi]
  A --> D[Internet backend]
  B --> E[UnityOS peek]
  C --> E
  D --> E
```

| Channel | Works with no network? | Best for |
| --- | :---: | --- |
| Bluetooth LE | Yes | Default. Phones in the same room. |
| Local Wi-Fi | Yes, if on the same network or the S24's hotspot | Backup when Bluetooth is busy (see Air Lock). |
| Internet | No | Distance, or when both nearby links fail. Events queue and retry. |

## Secret controls cheat sheet

Hold durations are yours to set in **Backstage → Secret Controls**. Wait for the haptic pulse
before you let go.

```
 ┌─────────────────────────────────────────┐
 │  ⌫ hold  = Backstage          [ 0 hold ]│  0 hold  → capture OFF
 │                                         │
 │   AC     ±      %   ÷                   │  % hold  → Air Lock press (1 → 2 → 3, repeat)
 │   7      8      9   ×                   │
 │   4      5      6   −                   │  1–9 hold → load profile, clear, flash fields
 │   1      2      3   +                   │
 │   0             .   =                   │  = hold  → fake Lock Screen
 └─────────────────────────────────────────┘
 Long-press the app icon: Lock · Air Lock          Volume buttons: Air Lock trigger (optional)
```

| Gesture | Result |
| --- | --- |
| Hold `1`–`9` | Loads that profile, clears the display, flashes its field labels. |
| Hold `0` | Capture off. Nothing is sent. |
| Hold `⌫` | Opens Backstage (profiles, secret controls, lock screen, Air Lock). |
| Hold `=` | Fake Lock Screen. |
| Hold `%` | Next Air Lock press (see below). Normal tap still does percent. |
| Icon quick action **Lock** | Shows the fake Lock Screen from the Home Screen. |
| Icon quick action **Air Lock** | Fake Lock Screen, then runs the keyboard automation. |
| Volume buttons | Optional Air Lock trigger (off by default; toggle in Backstage → Air Lock). |

## Effect 1: Peek (mind reading)

```mermaid
graph TD
  S((Start)) --> L[Hold a digit to load the profile]
  L --> H[Hand over the phone]
  H --> T[Spectator calculates, e.g. 3 x 12 x 7]
  T --> P[Peek on S24 updates live]
  P --> R[Press = : result locks in]
  R --> Z[You reveal]
```

1. Load the profile *before* the phone leaves your hands; the clear doubles as a reset.
2. Spectator keys the numbers. The peek shows the profile, each number, operators and the result
   *as typed*, before they press `=`.
3. Single-field profile: the **result** is the secret. Multi-field profile: **each number** fills
   one field in order. See the calculator guide for building profiles.
4. Afterwards hold `0` so later use is not captured.

**Notes as the decoy.** Same peek, different cover: the spectator types in what looks like Apple
Notes, and you read it line by line on the S24. It sends only while Notes is in front.

## Effect 2: The fake Lock Screen

Hold `=` and the calculator becomes a convincing iOS 26 Lock Screen: clock, wallpaper, swipe up,
passcode pad. The spectator enters their "passcode"; it accepts any code of the length you set,
drops to the real Home Screen, and **remembers the code** for Air Lock. It also appears by itself
after the idle time you set (Backstage → Lock screen → Auto-Lock), like a real phone.

Set wallpaper, dot count (match the real phone), Face ID attempt and Reduce Motion in
**Backstage → Lock screen** so it matches the real one.

> It is theatre, not security. It verifies nothing and locks nothing.

## Effect 3: Air Lock (the phone types for you)

Your iPhone becomes a Bluetooth keyboard bonded to a **helper's** iPhone. It types the captured
code to unlock it, then ghost-writes the calculator's last result into whatever is open there
(for example a Notes draft).

### One-time setup (do this at home)

1. Backstage → Air Lock → **Keyboard mode** on.
2. On the helper's iPhone: Settings → Bluetooth → pair with your phone as a keyboard.
3. Backstage → Air Lock: check **Status** shows connected, then **Run a stage by hand** to
   rehearse Wake, Show keypad, Enter code, Ghost-write.
4. Pick sources: code and number each use *Last captured* (live from the spectator) or *Saved*.

### The live sequence: three secret `%` holds

```mermaid
graph LR
  A((Start)) --> B[Hold % : Keyboard mode on]
  B --> C[Hold % : wake, keypad, code]
  C --> D[Hold % : ghost-write number]
  D --> B
```

| Press | What happens | Look for |
| --- | --- | --- |
| **1** | Keyboard mode on. The radio is handed to Air Lock. | Helper's phone shows connected. |
| **2** | Wake, show keypad, type the captured code as one timed burst. | Helper's phone unlocks. |
| **3** | Ghost-writes the last calculator result into the helper's open app. | The number appears. |

After press 3 it wraps to press 1 for the next performance. A press that cannot do anything yet
(not paired, no code captured) still counts and moves on, so rehearse in Backstage with
**Fire next press** and **Reset to 1st press**.

### Two radios, one antenna

iOS allows one Bluetooth advertisement at a time. While Keyboard mode is on, **peek over
Bluetooth pauses**. Wi-Fi peek keeps working if both phones share a network or the S24's hotspot.
Turning Keyboard mode off gives the radio back. Plan the order: do the peek reveal first, or put
the iPhone on the S24's hotspot before you start Air Lock.

### Android as the helper

Air Lock speaks standard Bluetooth keyboard (HID). Android phones accept those, but the wake and
keypad keystrokes are tuned for iPhone and **have not been tested against Android**. Rehearse
before relying on it.

## Before every show

- [ ] iPhone: right profile loaded; Backstage status reads `Capturing: slot · name`.
- [ ] Bluetooth and Local Network permissions granted on first launch.
- [ ] UnityOS: top bar shows at least one green link (Bluetooth, Wi-Fi, internet).
- [ ] Peek brightness set for the room (UnityOS → Settings → Peek).
- [ ] Air Lock: helper bonded, status connected, rehearsed once end to end.
- [ ] Lock screen wallpaper and dot count match the real phone.
- [ ] Calculator cleared with `AC`; history cleared if expressions must not linger (it keeps 72 hours).
- [ ] Stay in the app: only the app in front is on the air. Don't switch away before the
  information arrives.

## When something goes wrong

| Symptom | Fix |
| --- | --- |
| Peek stops updating | Check the three status icons on UnityOS. Bring the app to the front; Bluetooth reconnects within seconds. |
| Peek dead after Air Lock | Keyboard mode owns Bluetooth. Turn it off, or rely on Wi-Fi/hotspot. |
| Helper's phone ignores Air Lock | Backstage → Air Lock → Re-pair (forget the pairing on both phones first). |
| Wrong profile loaded | Hold the correct digit again. |
| Spectator saw the field flash | Pass it off as a calculator mode; load before they are watching. |
| Fake Lock Screen appears early | Swipe up, enter any code, back to the Home Screen. Raise or disable Auto-Lock. |
| Air Lock press out of order | Backstage → Air Lock → Reset to 1st press. |

## Ground rules

Only the performer's own devices and a **consenting, pre-bonded helper** are involved. Air Lock
never scans for, discovers or reads anything back from other devices. Keep the secret holds out of
the spectator's sight and keep the guide off their phone.
