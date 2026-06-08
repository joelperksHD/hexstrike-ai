# Ghost Sniffer — Ride Setup Guide
*For: ESP32 Feather + MCP2515 CAN module + SD card*

## What you need

| Part | Where to get | Cost |
|------|-------------|------|
| Adafruit HUZZAH32 Feather ESP32 | Adafruit #3405 | ~$20 |
| MCP2515 CAN module (any breakout) | Amazon / eBay | ~$5 |
| MCP2515 crystal | Most modules ship with 8MHz — check the silver can on the PCB | — |
| Micro SD card module (or Feather SD Wing) | Amazon / Adafruit | ~$7 |
| Micro SD card (any, 4GB+ is fine) | — | ~$5 |
| OBD2/DLC 4-pin pigtail (or make your own) | Amazon "4-pin DLC pigtail" | ~$8 |
| Small project box | Any | ~$5 |
| USB battery pack (5V) | Anything 5V USB | ~ |

**Total hardware cost: ~$50 if you don't have it yet**

---

## Wiring

### MCP2515 to ESP32 Feather

```
MCP2515       ESP32 Feather HUZZAH32
─────────     ──────────────────────
VCC       ->  3V3
GND       ->  GND
CS        ->  GPIO 33
INT       ->  GPIO 27
SCK       ->  GPIO 14  (VSPI)
MOSI      ->  GPIO 13  (VSPI)
MISO      ->  GPIO 12  (VSPI)
CANH      ->  DLC Pin 1 (white/red wire on bike)
CANL      ->  DLC Pin 3 (white/black wire on bike)
```

### SD Card to ESP32 Feather (shares SPI bus with CAN)

```
SD Module     ESP32 Feather
─────────     ─────────────
VCC       ->  3V3
GND       ->  GND
CS        ->  GPIO 15
SCK       ->  GPIO 14  (same as CAN SCK — shared bus, OK)
MOSI      ->  GPIO 13  (same as CAN MOSI)
MISO      ->  GPIO 12  (same as CAN MISO)
```

### 2021 Road King DLC Connector (under seat)

```
DLC Pin 1  ->  CANH on MCP2515  (white wire with red stripe)
DLC Pin 2  ->  GND              (black wire)
DLC Pin 3  ->  CANL on MCP2515  (white wire with black stripe)
DLC Pin 4  ->  +12V (DO NOT CONNECT to ESP32 directly — use for power if you want)
```

**DLC location on Road King:** Right side under seat near battery area — 4-pin square connector.

---

## Arduino Library Install

Open Arduino IDE → Tools → Manage Libraries, install:

1. **mcp_can** by coryjfowler (search "MCP_CAN")
2. **SD** — comes with Arduino, should already be there
3. **ESP32** board support — if not installed: File → Preferences → add `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json` to board manager URLs, then install "esp32 by Espressif"

---

## Crystal Speed — Important

Open `ghost_sniffer.ino` and check this line:

```cpp
#define CAN_CLOCK    MCP_8MHZ
```

Look at your MCP2515 module — find the small silver metal can (the crystal):
- Marked **8.000** or **8MHz** → use `MCP_8MHZ` ✅ (most common)
- Marked **16.000** or **16MHz** → change to `MCP_16MHZ`

Wrong crystal setting = garbled data / no frames received.

---

## Flash and Test on Bench First

Before the ride, test it on the bench:

1. Insert a formatted FAT32 SD card
2. Power the ESP32 via USB
3. Open Serial Monitor at 115200 baud
4. Should see: `SD OK`, `CAN OK — 500 kbps listen-only`, `Logging to /LOG_0001.CSV`
5. Connect DLC to a powered-up bike (key on, engine off)
6. You should immediately see frames scrolling in Serial Monitor
7. Key off, pull SD card, open CSV on laptop — verify data is there

---

## Ride Day Protocol

### Before you leave

1. Format SD card FAT32 (do this fresh each session — faster writes, no fragmentation)
2. Insert SD card
3. Tape or velcro the whole assembly in the saddlebag or under seat — away from heat
4. Power ESP32 from the DLC pin 4 (+12V) through a small 12V→5V USB buck converter (~$6 on Amazon), OR use a USB battery pack
5. Plug DLC pigtail into the bike's DLC
6. LED should blink fast (every 100ms) = logging

### On the ride

The logger runs automatically — you don't need to do anything.
Every CAN frame on the HDLAN bus gets timestamped and written to the SD card.

**Priority actions to do on the ride:**

| Action | What to do | Why |
|--------|-----------|-----|
| Turn signal left | Flick left signal on, hold 5 seconds, cancel | Isolate turn L message |
| Turn signal right | Same with right | Isolate turn R message |
| Brake only | Squeeze brake, hold, release | Isolate brake message |
| Horn | Short beep | Isolate horn message |
| High beam | Flash high beam 3x | Isolate high beam |
| Hazards | Hazards on 5 sec, off | Isolate hazard message |
| Audio on/off | Turn radio on, pause, turn off | Find amp trigger message |
| Idle at stop for 2 min | Just sit | Capture heartbeat cycle |

Each action takes ~10 seconds. You can do all of these in a parking lot before the actual cruise.

### After the ride

1. Key off — wait 5 seconds for SD to flush
2. Power off ESP32 (unplug DLC or kill power)
3. Pull SD card — you'll have `LOG_0001.CSV`
4. Copy to your laptop

---

## Reading the Log

The CSV columns are:

```
millis, id_hex, dlc, b0, b1, b2, b3, b4, b5, b6, b7, extended
```

- `millis` = timestamp in milliseconds since power-on
- `id_hex` = CAN message ID in hex (this is what you want to decode)
- `dlc` = data length (bytes)
- `b0-b7` = data bytes in hex
- `extended` = 1 if extended frame (29-bit ID), 0 if standard (11-bit)

**Quick analysis — find turn signal message:**
Open in Excel or grep the CSV:
1. Find the timestamp range when you activated left turn
2. Look for message IDs that appear in that range but NOT in baseline idle traffic
3. That ID is your left turn signal command — record it in `wiring-diagrams/04-CAN-MESSAGE-LOGBOOK.md`

---

## Troubleshooting

| Symptom | Likely cause | Fix |
|---------|-------------|-----|
| Serial shows "CAN init FAILED" | Wrong CS pin or wrong crystal | Check wiring, change `CAN_CLOCK` value |
| Serial shows "SD init FAILED" | SD not formatted FAT32 or bad CS pin | Reformat card, check GPIO 15 wiring |
| CAN OK but no frames | Wrong CAN speed (unlikely — HDLAN is 500k) | Try 250kbps as sanity check |
| Garbled / garbage data | Wrong crystal setting | Change `MCP_8MHZ` to `MCP_16MHZ` or vice versa |
| LED solid on (not blinking) | Code crashed | Open Serial Monitor to see error |
| CSV file empty | Power cut before flush | Check power source stability |
| Lots of frames but can't identify signals | Need to do stimulus-isolation logging | Park, do each action separately, label the timestamps |

---

## What to Expect Volume-Wise

HDLAN on a 2021 Road King at idle generates roughly:
- 50–200 frames/second at idle (heartbeats, module status)
- Bursts up to 500+ frames/second during switch events
- A 30-minute ride = roughly 1–5 MB of CSV data (well within SD card capacity)

The ESP32 at 240MHz handles this easily. The bottleneck is SD write speed — FAT32 formatted card is important, don't use a card that's been through too many write cycles.
