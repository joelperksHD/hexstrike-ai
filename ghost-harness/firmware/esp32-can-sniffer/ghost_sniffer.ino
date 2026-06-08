/*
 * Ghost Harness — CAN Sniffer for ESP32 Feather + MCP2515
 *
 * Target hardware:
 *   - Adafruit HUZZAH32 Feather ESP32
 *   - MCP2515 CAN module (any common breakout, SPI)
 *   - Adafruit Feather SD Wing (or any SPI SD module)
 *
 * Logs every HDLAN frame to SD card as CSV with millisecond timestamps.
 * LED feedback so you know status without a laptop.
 * New log file created on every power-on — never overwrites old data.
 *
 * WIRING (adjust pins to match your board):
 *   MCP2515 CS   -> GPIO 33
 *   MCP2515 INT  -> GPIO 27
 *   MCP2515 SCK  -> GPIO 14  (VSPI SCK)
 *   MCP2515 MOSI -> GPIO 13  (VSPI MOSI)
 *   MCP2515 MISO -> GPIO 12  (VSPI MISO)
 *   MCP2515 VCC  -> 3.3V
 *   MCP2515 GND  -> GND
 *
 *   SD Card CS   -> GPIO 15  (change if using SD Wing default)
 *   SD Card SCK  -> GPIO 14  (shared SPI bus)
 *   SD Card MOSI -> GPIO 13
 *   SD Card MISO -> GPIO 12
 *
 *   HD DLC Pin 1 (CAN-H, white/red)  -> MCP2515 CANH
 *   HD DLC Pin 3 (CAN-L, white/blk)  -> MCP2515 CANL
 *   HD DLC Pin 2 (GND)               -> GND
 *
 * Libraries needed (install via Arduino Library Manager):
 *   - mcp_can by coryjfowler  (search: "MCP_CAN")
 *   - SD  (built-in Arduino)
 *   - SPI (built-in Arduino)
 */

#include <SPI.h>
#include <SD.h>
#include <mcp_can.h>

// ── Pin definitions ─────────────────────────────────────────────────────────
#define CAN_CS_PIN   33
#define CAN_INT_PIN  27
#define SD_CS_PIN    15
#define LED_PIN       2    // Feather built-in LED (GPIO 2 on HUZZAH32)
#define BTN_PIN      -1    // Optional: wire a button to a GPIO for manual log toggle
                           // Set to -1 to disable (auto-log always on)

// ── CAN speed ────────────────────────────────────────────────────────────────
// HDLAN runs at 500 kbps.
#define CAN_SPEED    CAN_500KBPS
#define CAN_CLOCK    MCP_8MHZ   // Match your MCP2515 crystal (8MHz or 16MHz on most modules)
                                // Common: 8MHz = blue modules, 16MHz = some green modules
                                // If you get garbage frames, try MCP_16MHZ here

// ── Globals ───────────────────────────────────────────────────────────────────
MCP_CAN CAN(CAN_CS_PIN);

File logFile;
char logFileName[24];
uint32_t frameCount = 0;
bool sdReady = false;
bool canReady = false;

// LED blink state
uint32_t lastBlink = 0;
bool ledState = false;

// ── LED patterns ─────────────────────────────────────────────────────────────
#define BLINK_FAST    100   // ms — CAN OK, logging
#define BLINK_SLOW    800   // ms — waiting / idle
#define BLINK_ERROR   250   // ms — error state (SD or CAN fail)

void blinkLED(uint16_t interval) {
  if (millis() - lastBlink >= interval) {
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
    lastBlink = millis();
  }
}

// ── SD helpers ───────────────────────────────────────────────────────────────
bool initSD() {
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("SD init FAILED — check card and wiring");
    return false;
  }
  Serial.println("SD OK");
  return true;
}

void createLogFile() {
  // Find the next available log number (LOG_0001.CSV, LOG_0002.CSV, ...)
  uint16_t n = 1;
  do {
    snprintf(logFileName, sizeof(logFileName), "/LOG_%04d.CSV", n++);
  } while (SD.exists(logFileName) && n < 9999);

  logFile = SD.open(logFileName, FILE_WRITE);
  if (!logFile) {
    Serial.print("Could not create ");
    Serial.println(logFileName);
    return;
  }
  // CSV header
  logFile.println("millis,id_hex,dlc,b0,b1,b2,b3,b4,b5,b6,b7,extended");
  logFile.flush();
  Serial.print("Logging to ");
  Serial.println(logFileName);
}

// ── Setup ────────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  delay(500);  // let serial settle
  Serial.println("\n=== Ghost Harness CAN Sniffer ===");

  // Init SD
  sdReady = initSD();
  if (sdReady) createLogFile();

  // Init CAN — listen-only mode (MCP_LISTENONLY) so we never transmit
  if (CAN.begin(MCP_ANY, CAN_SPEED, CAN_CLOCK) == CAN_OK) {
    CAN.setMode(MCP_LISTENONLY);
    attachInterrupt(digitalPinToInterrupt(CAN_INT_PIN), canISR, FALLING);
    canReady = true;
    Serial.println("CAN OK — 500 kbps listen-only");
  } else {
    Serial.println("CAN init FAILED — check wiring, CS pin, crystal speed");
  }

  if (canReady && sdReady) {
    Serial.println("Ready. Logging all frames.");
  } else {
    Serial.println("Init error — see above. LED will blink error pattern.");
  }
}

// ── CAN interrupt flag ────────────────────────────────────────────────────────
volatile bool canMsgPending = false;
void IRAM_ATTR canISR() { canMsgPending = true; }

// ── Loop ─────────────────────────────────────────────────────────────────────
void loop() {
  if (canMsgPending) {
    canMsgPending = false;
    readAndLog();
  }

  // Flush to SD every 200 frames to avoid data loss without hammering the card
  if (frameCount > 0 && frameCount % 200 == 0 && logFile) {
    logFile.flush();
  }

  // LED feedback
  if (!canReady || !sdReady) {
    blinkLED(BLINK_ERROR);
  } else {
    blinkLED(BLINK_FAST);
  }
}

// ── Read one frame and write to SD ───────────────────────────────────────────
void readAndLog() {
  if (!CAN_MSGAVAIL == CAN.checkReceive()) return;

  long unsigned int rxId;
  uint8_t dlc;
  uint8_t rxBuf[8];

  CAN.readMsgBuf(&rxId, &dlc, rxBuf);

  bool extended = (rxId & 0x80000000) != 0;
  uint32_t id = rxId & 0x1FFFFFFF;  // strip extended flag

  uint32_t ts = millis();

  // Print to serial (helpful when connected to laptop)
  Serial.printf("%8lu  ID: %03X  DLC: %d  ", ts, id, dlc);
  for (uint8_t i = 0; i < dlc; i++) Serial.printf("%02X ", rxBuf[i]);
  Serial.println();

  // Write to SD CSV
  if (logFile) {
    logFile.printf("%lu,%03X,%d", ts, id, dlc);
    for (uint8_t i = 0; i < 8; i++) {
      if (i < dlc) logFile.printf(",%02X", rxBuf[i]);
      else         logFile.print(",");
    }
    logFile.printf(",%d\n", extended ? 1 : 0);
    frameCount++;
  }
}
