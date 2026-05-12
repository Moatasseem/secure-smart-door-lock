#ifndef FSM_H
#define FSM_H

typedef enum {
  STATE_LOCKED,
  STATE_UNLOCKED,
  STATE_LOCKDOWN
} fsm_state_t;

typedef enum {
  EVENT_CORRECT_PIN,
  EVENT_WRONG_PIN,
  EVENT_TIMEOUT,
   EVENT_LOCKDOWN_TRIGGER,
  EVENT_LOCKDOWN_EXPIRED,
  EVENT_LOCK_BUTTON
} fsm_event_t;

void fsm_init();
fsm_state_t fsm_get_state();
void fsm_transition(fsm_event_t event);

#endif