// wifi_reveal — a close-up card reveal for the Wi-Fi page.
//
// Broadcasts a small, FIXED set of beacon frames that all read the same card
// (e.g. "QUEEN OF HEARTS"), framed with suit icons, each with its own BSSID so
// a phone shows them as separate rows instead of collapsing them into one.
// A spectator opens their native Wi-Fi settings and the list is full of their
// card.
//
// This is a performance prop, not a flooder: one card, a dozen-ish beacons, up
// only while performing, and it auto-stops after AUTO_DISARM_MS as a safety.
// Don't point it at a real nearby SSID.
//
// Driven over serial @115200 (the S24/UnityOS speaks this; also usable by hand):
//   C<rr><s>   select card: rank 01-13, suit 1-4    e.g. C123 = Queen of Hearts
//   N<nn>      set row count (clamped 1..MAX_ROWS)
//   A  or  s   arm (start broadcasting)
//   X  or  x   disarm (stop)
//   ?          print status
// Every command replies with a status line:  card=... suit=... n=.. state=..

#include <WiFi.h>
#include "esp_wifi.h"

// ---- config ---------------------------------------------------------------
static const uint8_t kChannel = 6;          // 2.4 GHz channel to broadcast on
static const uint8_t kDefaultRank = 12;     // Queen  (bench default)
static const uint8_t kDefaultSuit = 3;      // Hearts (per suit table below)
static const uint8_t kDefaultRows = 12;
static const uint8_t MAX_ROWS = 24;         // clamp: keeps the "turn it up"
                                            // knob a prop, not a flood
static const uint32_t AUTO_DISARM_MS = 110000;  // self-stop if left armed

// Suit table — index 1..4. Change this mapping to whatever you drill.
// Default: 1=Spades 2=Diamonds 3=Hearts 4=Clubs.
struct Suit { const char *word; const char *icon; };  // icon is UTF-8 (3 bytes)
static const Suit kSuits[5] = {
    {"", ""},                       // 0 unused
    {"SPADES",   "♠"},         // 1 ♠
    {"DIAMONDS", "♦"},         // 2 ♦
    {"HEARTS",   "♥"},         // 3 ♥
    {"CLUBS",    "♣"},         // 4 ♣
};
static const char *const kRanks[14] = {
    "", "ACE", "2", "3", "4", "5", "6", "7", "8", "9", "10",
    "JACK", "QUEEN", "KING",
};

// ---- state ----------------------------------------------------------------
static uint8_t gRank = kDefaultRank;
static uint8_t gSuit = kDefaultSuit;
static uint8_t gWantRows = kDefaultRows;
static bool gBroadcasting = false;          // boot idle; arm with 'A'/'s'
static uint32_t gArmedAt = 0;

static char gSsids[MAX_ROWS][33];           // generated SSIDs (<=32 bytes + NUL)
static uint8_t gSsidCount = 0;
static char gCardName[40];                  // plain "QUEEN OF HEARTS" for status

static char gLine[48];                      // serial input accumulator
static uint8_t gLineLen = 0;

// The ESP-IDF rejects hand-built management frames unless this check is
// overridden. Build with -Wl,--allow-multiple-definition so our copy wins.
extern "C" int ieee80211_raw_frame_sanity_check(int32_t, int32_t, int32_t) {
  return 0;
}

static const uint8_t kBeaconTemplate[] = {
    0x80, 0x00, 0x00, 0x00,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff,              // dest: broadcast
    0x02, 0x51, 0x45, 0x45, 0x4e, 0x00,              // src / BSSID (per row)
    0x02, 0x51, 0x45, 0x45, 0x4e, 0x00,              // BSSID       (per row)
    0x00, 0x00,                                      // seq / frag
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // timestamp
    0x64, 0x00,                                      // beacon interval
    0x01, 0x04,                                      // capabilities: ESS, open
    0x00, 0x00,                                      // SSID tag + length
};
static const uint8_t kBeaconTail[] = {
    0x01, 0x08, 0x82, 0x84, 0x8b, 0x96, 0x24, 0x30, 0x48, 0x6c,  // rates
    0x03, 0x01, kChannel,                                        // DS: channel
};

// ---- SSID generation ------------------------------------------------------
// Build the card's plain name, then fill gSsids with up to gWantRows distinct
// rows: the same name framed by a varying number of suit icons left/right.
// Each distinct (prefix,suffix) icon count makes a distinct SSID that still
// reads as the card. Variants that would exceed 32 bytes are skipped, which
// naturally caps row count for longer card names (e.g. DIAMONDS/CLUBS).
static void regenerate() {
  snprintf(gCardName, sizeof(gCardName), "%s OF %s",
           kRanks[gRank], kSuits[gSuit].word);
  const char *icon = kSuits[gSuit].icon;

  gSsidCount = 0;
  for (int total = 1; total <= 8 && gSsidCount < gWantRows; ++total) {
    for (int pre = 0; pre <= total && gSsidCount < gWantRows; ++pre) {
      int suf = total - pre;
      if (pre > 4 || suf > 4) continue;

      char s[48];
      int n = 0;
      for (int i = 0; i < pre; ++i) n += snprintf(s + n, sizeof(s) - n, "%s", icon);
      if (pre) n += snprintf(s + n, sizeof(s) - n, " ");
      n += snprintf(s + n, sizeof(s) - n, "%s", gCardName);
      if (suf) n += snprintf(s + n, sizeof(s) - n, " ");
      for (int i = 0; i < suf; ++i) n += snprintf(s + n, sizeof(s) - n, "%s", icon);

      if (n <= 32) {                       // 802.11 SSID byte cap
        memcpy(gSsids[gSsidCount], s, n + 1);
        ++gSsidCount;
      }
    }
  }
}

static void sendBeacon(const char *ssid, uint8_t bssidTag) {
  const size_t ssidLen = strlen(ssid);
  if (ssidLen > 32) return;

  uint8_t pkt[sizeof(kBeaconTemplate) + 32 + sizeof(kBeaconTail)];
  size_t n = sizeof(kBeaconTemplate);
  memcpy(pkt, kBeaconTemplate, n);
  pkt[10] = pkt[16] = 0x02;                // locally-administered BSSID
  pkt[15] = pkt[21] = bssidTag;
  pkt[37] = (uint8_t)ssidLen;
  memcpy(pkt + n, ssid, ssidLen); n += ssidLen;
  memcpy(pkt + n, kBeaconTail, sizeof(kBeaconTail)); n += sizeof(kBeaconTail);
  esp_wifi_80211_tx(WIFI_IF_STA, pkt, n, false);
}

static void startRadio() {
  WiFi.mode(WIFI_MODE_STA);
  esp_wifi_set_storage(WIFI_STORAGE_RAM);
  esp_wifi_start();
  esp_wifi_set_promiscuous(true);          // allow raw TX to leave the radio
  esp_wifi_set_channel(kChannel, WIFI_SECOND_CHAN_NONE);
}

static void status() {
  Serial.printf("card=%s suit=%u n=%u/%u state=%s ch=%u\n",
                gCardName, gSuit, gSsidCount, gWantRows,
                gBroadcasting ? "armed" : "idle", kChannel);
}

static void arm()    { gBroadcasting = true;  gArmedAt = millis(); status(); }
static void disarm() { gBroadcasting = false; status(); }

// ---- serial command handling ----------------------------------------------
static void processLine() {
  if (gLineLen == 0) return;
  gLine[gLineLen] = '\0';
  switch (gLine[0]) {
    case 'C': case 'c': {                  // C<rr><s>
      if (gLineLen >= 4) {
        int rank = (gLine[1] - '0') * 10 + (gLine[2] - '0');
        int suit = gLine[3] - '0';
        if (rank >= 1 && rank <= 13 && suit >= 1 && suit <= 4) {
          gRank = rank; gSuit = suit; regenerate();
        } else { Serial.println("err: rank 01-13, suit 1-4"); }
      }
      status(); break;
    }
    case 'N': case 'n': {                  // N<nn>
      int want = atoi(gLine + 1);
      if (want < 1) want = 1;
      if (want > MAX_ROWS) want = MAX_ROWS;
      gWantRows = want; regenerate(); status(); break;
    }
    case 'A': case 'a': arm();    break;
    case 'X':           disarm(); break;
    case '?':           status(); break;
    default:            status(); break;
  }
  gLineLen = 0;
}

void setup() {
  Serial.begin(115200);
  regenerate();
  startRadio();
  Serial.println("wifi_reveal ready");
  status();
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      processLine();
    } else if (gLineLen == 0 && (c == 's' || c == 'S')) {
      arm();                               // bare keypress, no newline needed
    } else if (gLineLen == 0 && c == 'x') {
      disarm();
    } else if (gLineLen == 0 && c == '?') {
      status();
    } else if (gLineLen < sizeof(gLine) - 1) {
      gLine[gLineLen++] = c;
    }
  }

  if (gBroadcasting) {
    if (millis() - gArmedAt > AUTO_DISARM_MS) {
      Serial.println("auto-stop (timeout)");
      disarm();
    } else {
      for (uint8_t i = 0; i < gSsidCount; ++i) sendBeacon(gSsids[i], 0x10 + i);
    }
  }
  delay(100);
}
