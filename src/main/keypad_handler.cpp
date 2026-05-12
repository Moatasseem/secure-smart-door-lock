#include "keypad_handler.h"
#include <Arduino.h>

#define ROWS 4
#define COLS 4
#define DEBOUNCE_MS 20

static const byte ROW_PINS[ROWS] = {13, 12, 14, 27};
static const byte COL_PINS[COLS] = {26, 25, 33, 32};

static const char KEYS[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

static bool last_key_state[ROWS][COLS];
static unsigned long last_press_time = 0;

void keypad_init() {
  for (int r = 0; r < ROWS; r++) {
    pinMode(ROW_PINS[r], OUTPUT);
    digitalWrite(ROW_PINS[r], HIGH);
  }
  for (int c = 0; c < COLS; c++) {
    pinMode(COL_PINS[c], INPUT_PULLUP);
  }
  memset(last_key_state, false, sizeof(last_key_state));
}

char keypad_scan() {
  if (millis() - last_press_time < DEBOUNCE_MS) {
    return '\0';
  }

  for (int r = 0; r < ROWS; r++) {
    for (int i = 0; i < ROWS; i++) {
      digitalWrite(ROW_PINS[i], (i == r) ? LOW : HIGH);
    }
    for (int c = 0; c < COLS; c++) {
      bool is_pressed = (digitalRead(COL_PINS[c]) == LOW);
      if (is_pressed && !last_key_state[r][c]) {
        last_key_state[r][c] = true;
        last_press_time = millis();
        return KEYS[r][c];
      }
      if (!is_pressed) {
        last_key_state[r][c] = false;
      }
    }
  }
  return '\0';
}