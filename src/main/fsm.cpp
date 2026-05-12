#include "fsm.h"
#include <Arduino.h>

static fsm_state_t current_state = STATE_LOCKED;

void fsm_init() {
  current_state = STATE_LOCKED;
}

fsm_state_t fsm_get_state() {
  return current_state;
}

void fsm_transition(fsm_event_t event) {

  switch (current_state) {

    case STATE_LOCKED:
      if (event == EVENT_CORRECT_PIN) {
        current_state = STATE_UNLOCKED;
        Serial.println("[FSM] LOCKED → UNLOCKED");
      }
      else if (event == EVENT_WRONG_PIN) {
        current_state = STATE_LOCKED;
        Serial.println("[FSM] LOCKED → LOCKED (wrong PIN)");
      }
      else if (event == EVENT_LOCKDOWN_TRIGGER) {
        current_state = STATE_LOCKDOWN;
        Serial.println("[FSM] LOCKED → LOCKDOWN");
      }
      break;

    case STATE_UNLOCKED:
      if (event == EVENT_LOCK_BUTTON) {
        current_state = STATE_LOCKED;
        Serial.println("[FSM] UNLOCKED → LOCKED (manual)");
      }
      else if (event == EVENT_TIMEOUT) {
        current_state = STATE_LOCKED;
        Serial.println("[FSM] UNLOCKED → LOCKED (timeout)");
      }
      break;

    case STATE_LOCKDOWN:
      if (event == EVENT_LOCKDOWN_EXPIRED) {
        current_state = STATE_LOCKED;
        Serial.println("[FSM] LOCKDOWN → LOCKED (expired)");
      }
      break;
  }
}