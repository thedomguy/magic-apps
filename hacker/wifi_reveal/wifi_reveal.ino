// wifi_reveal — a close-up card reveal for the Wi-Fi page.
//
// Broadcasts a small, FIXED set of beacon frames that all read
// "QUEEN OF HEARTS" (framed with heart icons), each with its own BSSID so a
// phone shows them as separate rows instead of collapsing them into one.
// The result: a spectator opens their native Wi-Fi settings and the list is
// full of their card.
//
// This is a performance prop, not a flooder: one card name, a dozen beacons,
// up only while you're performing. Do NOT point it at a real nearby SSID and
// turn it off (serial 'x', or just cut power) the moment the beat lands.
//
// Serial control @115200:  s = start broadcasting   x = stop

#include <WiFi.h>
#include "esp_wifi.h"

// ---- the reveal -----------------------------------------------------------
// Every entry renders as QUEEN OF HEARTS; the heart framing varies only so the
// phone keeps them as distinct rows. Set ICONS to 0 if a spectator's device
// shows the heart as a box. Keep each string <= 32 bytes (a heart is 3 bytes).
#define ICONS 1

#if ICONS
static const char *const kReveals[] = {
    "♥ QUEEN OF HEARTS ♥",
    "♥♥ QUEEN OF HEARTS ♥",
    "♥ QUEEN OF HEARTS ♥♥",
    "♥♥ QUEEN OF HEARTS ♥♥",
    "♥ QUEEN OF HEARTS",
    "QUEEN OF HEARTS ♥",
    "♥♥ QUEEN OF HEARTS",
    "QUEEN OF HEARTS ♥♥",
    "♥♥♥ QUEEN OF HEARTS",
    "QUEEN OF HEARTS ♥♥♥",
    "♥ QUEEN OF HEARTS ♥♥♥",
    "♥♥♥ QUEEN OF HEARTS ♥",
};
#else
// Plain fallback — trailing dots keep the rows distinct but near-identical.
static const char *const kReveals[] = {
    "QUEEN OF HEARTS",   "QUEEN OF HEARTS.",   "QUEEN OF HEARTS..",
    "QUEEN OF HEARTS...", "QUEEN OF HEARTS ",  "QUEEN OF HEARTS  ",
    "QUEEN OF HEARTS   ", "QUEEN OF HEARTS .", "QUEEN OF HEARTS ..",
    "QUEEN OF HEARTS ...", "QUEEN OF HEARTS. ", "QUEEN OF HEARTS.. ",
};
#endif

static const size_t kRevealCount = sizeof(kReveals) / sizeof(kReveals[0]);

static const uint8_t kChannel = 6;  // 2.4 GHz channel to broadcast on

// Beacon frame template. Offsets filled in per row: BSSID (10,16) and the
// SSID element (starting at 38). 802.11 mgmt header + fixed params + tagged.
static const uint8_t kBeaconTemplate[] = {
    0x80, 0x00,                          // frame control: beacon
    0x00, 0x00,                          // duration
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff,  // dest: broadcast
    0x02, 0x51, 0x45, 0x45, 0x4e, 0x00,  // src / BSSID (set per row)
    0x02, 0x51, 0x45, 0x45, 0x4e, 0x00,  // BSSID        (set per row)
    0x00, 0x00,                          // seq / frag
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // timestamp
    0x64, 0x00,                          // beacon interval (100 TU)
    0x01, 0x04,                          // capabilities: ESS, open
    0x00, 0x00,                          // SSID tag + length (length set here)
    // SSID bytes get inserted here; the tail below is appended after them.
};

// Tail: supported rates + DS (channel) parameter, appended after the SSID.
static const uint8_t kBeaconTail[] = {
    0x01, 0x08, 0x82, 0x84, 0x8b, 0x96, 0x24, 0x30, 0x48, 0x6c,  // rates
    0x03, 0x01, kChannel,                                        // DS: channel
};

static bool gBroadcasting = false;  // boot idle; arm with serial 's'

// The ESP-IDF rejects hand-built management frames unless this sanity check is
// overridden. Defining it here (weak symbol in the SDK) lets esp_wifi_80211_tx
// send our beacons. Standard approach for raw 802.11 TX on ESP32.
extern "C" int ieee80211_raw_frame_sanity_check(int32_t, int32_t, int32_t) {
  return 0;
}

static void startRadio() {
  WiFi.mode(WIFI_MODE_STA);
  esp_wifi_set_storage(WIFI_STORAGE_RAM);
  esp_wifi_start();
  esp_wifi_set_channel(kChannel, WIFI_SECOND_CHAN_NONE);
}

static void sendBeacon(const char *ssid, uint8_t bssidTag) {
  const size_t ssidLen = strlen(ssid);
  if (ssidLen > 32) return;  // 802.11 SSID cap

  uint8_t pkt[sizeof(kBeaconTemplate) + 32 + sizeof(kBeaconTail)];
  size_t n = sizeof(kBeaconTemplate);
  memcpy(pkt, kBeaconTemplate, n);

  // Unique, locally-administered BSSID per row so phones don't dedupe them.
  pkt[10] = pkt[16] = 0x02;
  pkt[15] = pkt[21] = bssidTag;

  pkt[37] = (uint8_t)ssidLen;        // SSID element length
  memcpy(pkt + n, ssid, ssidLen);    // SSID bytes
  n += ssidLen;
  memcpy(pkt + n, kBeaconTail, sizeof(kBeaconTail));
  n += sizeof(kBeaconTail);

  esp_wifi_80211_tx(WIFI_IF_STA, pkt, n, false);
}

void setup() {
  Serial.begin(115200);
  startRadio();
  Serial.printf("wifi_reveal: %u rows on channel %u — %s\n",
                (unsigned)kRevealCount, kChannel,
                gBroadcasting ? "BROADCASTING (x=stop)" : "idle (s=start)");
}

void loop() {
  // Serial toggle so you can arm/kill it without re-powering.
  while (Serial.available()) {
    const int c = Serial.read();
    if (c == 'x' || c == 'X') { gBroadcasting = false; Serial.println("stopped"); }
    if (c == 's' || c == 'S') { gBroadcasting = true;  Serial.println("broadcasting"); }
  }

  if (gBroadcasting) {
    for (size_t i = 0; i < kRevealCount; ++i) {
      sendBeacon(kReveals[i], (uint8_t)(0x10 + i));  // distinct BSSID per row
    }
  }
  delay(100);  // ~10 beacon bursts/sec per row — steady, not a flood
}
