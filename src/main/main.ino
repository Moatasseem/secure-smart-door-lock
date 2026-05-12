#include "fsm.h"
#include "auth.h"
#include "keypad_handler.h"
#include <Arduino.h>

#define LED_GREEN   2
#define LED_RED     4
#define LED_AMBER   5
#define BUZZER_PIN  18

#define AUTO_LOCK_MS   5000
#define LOCKDOWN_MS   30000

static char pin_buffer[5];
static int  pin_index = 0;
static int  failed_attempts = 0;

static unsigned long entered_unlocked_at = 0;
static unsigned long entered_lockdown_at = 0;

void set_leds_locked() {
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED,   LOW);
  digitalWrite(LED_AMBER, HIGH);
}

void set_leds_unlocked() {
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED,   LOW);
  digitalWrite(LED_AMBER, LOW);
}

void set_leds_lockdown() {
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED,   HIGH);
  digitalWrite(LED_AMBER, LOW);
}

void beep_correct() {
  tone(BUZZER_PIN, 1200, 200);
}

void beep_wrong() {
  tone(BUZZER_PIN, 400, 300);
}

void beep_alarm() {
  for (int i = 0; i < 3; i++) {
    tone(BUZZER_PIN, 300, 600);
    delay(700);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_GREEN,  OUTPUT);
  pinMode(LED_RED,    OUTPUT);
  pinMode(LED_AMBER,  OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  fsm_init();
  auth_init();
  keypad_init();

  set_leds_locked();

  Serial.println("=================================");
  Serial.println("  Secure Smart Door Lock");
  Serial.println("  State: LOCKED");
  Serial.println("  Type PIN then press #");
  Serial.println("  Press * to clear");
  Serial.println("  Press A to lock manually");
  Serial.println("=================================");
}

void loop() {

  fsm_state_t state = fsm_get_state();

  // Auto-lock timer
  if (state == STATE_UNLOCKED) {
    if (millis() - entered_unlocked_at > AUTO_LOCK_MS) {
      fsm_transition(EVENT_TIMEOUT);
      entered_unlocked_at = 0;
      set_leds_locked();
      Serial.println("[LOCK] Auto-locked.");
    }
  }

  // Lockdown expiry timer
  if (state == STATE_LOCKDOWN) {
    if (millis() - entered_lockdown_at > LOCKDOWN_MS) {
      failed_attempts = 0;
      fsm_transition(EVENT_LOCKDOWN_EXPIRED);
      entered_lockdown_at = 0;
      set_leds_locked();
      Serial.println("[LOCK] Lockdown expired. Reset to LOCKED.");
    }
    return;
  }

  // Read keypad
  char key = keypad_scan();
  if (key == '\0') return;

  Serial.print("[KEY] ");
  Serial.println(key);

  if (key == '#') {

    pin_buffer[pin_index] = '\0';

    Serial.print("[PIN] Submitted: ");
    for (int i = 0; i < pin_index; i++) Serial.print('*');
    Serial.println();

    if (pin_index == 0) {
      Serial.println("[PIN] Empty — ignored.");

    } else if (auth_check_pin(pin_buffer)) {
      failed_attempts = 0;
      fsm_transition(EVENT_CORRECT_PIN);
      entered_unlocked_at = millis();
      set_leds_unlocked();
      beep_correct();
      Serial.println("[LOCK] UNLOCKED.");

    } else {
      failed_attempts++;
      Serial.print("[LOCK] Wrong PIN. Attempt ");
      Serial.print(failed_attempts);
      Serial.println(" of 3.");
      beep_wrong();

      if (failed_attempts >= 3) {
        fsm_transition(EVENT_LOCKDOWN_TRIGGER);
        entered_lockdown_at = millis();
        set_leds_lockdown();
        beep_alarm();
        Serial.println("[LOCK] LOCKDOWN activated. 30 seconds.");
      } else {
        fsm_transition(EVENT_WRONG_PIN);
        set_leds_locked();
      }
    }

    pin_index = 0;
    memset(pin_buffer, 0, sizeof(pin_buffer));

  } else if (key == '*') {
    pin_index = 0;
    memset(pin_buffer, 0, sizeof(pin_buffer));
    Serial.println("[PIN] Cleared.");

  } else if (key == 'A') {
    if (fsm_get_state() == STATE_UNLOCKED) {
      fsm_transition(EVENT_LOCK_BUTTON);
      entered_unlocked_at = 0;
      set_leds_locked();
      Serial.println("[LOCK] Manually locked.");
    }

  } else if (key >= '0' && key <= '9') {
    if (pin_index < 4) {
      pin_buffer[pin_index] = key;
      pin_index++;
      Serial.print("[PIN] Digits so far: ");
      Serial.println(pin_index);
    } else {
      Serial.println("[PIN] Buffer full. Press # or *.");
    }
  }
}