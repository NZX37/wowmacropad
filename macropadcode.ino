#include <BleKeyboard.h>

// ---- EDIT THESE TWO LINES FOR YOUR BOARD ----
const uint8_t ROW_PINS[] = {7, 0, 1, 8};   // R0, R1, R2, R3 — inputs, pulled up
const uint8_t COL_PINS[] = {4, 5, 6};      // C0, C1, C2 — outputs, driven low to scan
// ----------------------------------------------

const uint8_t  NUM_ROWS = sizeof(ROW_PINS) / sizeof(ROW_PINS[0]);
const uint8_t  NUM_COLS = sizeof(COL_PINS) / sizeof(COL_PINS[0]);
const uint16_t NUM_KEYS = NUM_ROWS * NUM_COLS;

const uint32_t DEBOUNCE_MS = 5;
const uint32_t SETTLE_US   = 20;

bool     stableState[NUM_KEYS] = {0};
bool     lastRaw[NUM_KEYS]     = {0};
uint32_t lastChange[NUM_KEYS]  = {0};

BleKeyboard bleKeyboard("ESP32 Macropad");

void setup() {
  Serial.begin(115200);
  for (uint8_t r = 0; r < NUM_ROWS; r++) pinMode(ROW_PINS[r], INPUT_PULLUP);
  for (uint8_t c = 0; c < NUM_COLS; c++) pinMode(COL_PINS[c], INPUT);
  bleKeyboard.begin();
  Serial.printf("%u x %u = %u keys\n", NUM_ROWS, NUM_COLS, NUM_KEYS);
}

void loop() {
  uint32_t now = millis();

  for (uint8_t c = 0; c < NUM_COLS; c++) {
    pinMode(COL_PINS[c], OUTPUT);
    digitalWrite(COL_PINS[c], LOW);
    delayMicroseconds(SETTLE_US);

    for (uint8_t r = 0; r < NUM_ROWS; r++) {
      uint16_t idx = r * NUM_COLS + c;
      bool raw = digitalRead(ROW_PINS[r]) == LOW; // active-low

      if (raw != lastRaw[idx]) {
        lastChange[idx] = now;
        lastRaw[idx] = raw;
      }

      if ((now - lastChange[idx]) >= DEBOUNCE_MS && raw != stableState[idx]) {
        stableState[idx] = raw;
        if (raw && bleKeyboard.isConnected()) { // fire on press only
          bleKeyboard.print(idx);
          bleKeyboard.print(' ');
        }
      }
    }

    pinMode(COL_PINS[c], INPUT); // release column back to high-Z
  }

  delay(1);
}
 