#include <Arduino.h>
#include <modules/puzzle_module.h>
#include <rules.h>
#include <utils/debouncer.h>

const int RED_PIN = 21, GREEN_PIN = 19;
PuzzleModule module(StatusLight(RED_PIN, GREEN_PIN));

int LED_PINS[SWITCHES] = {15, 2, 4, 5, 18};
int SWITCH_PINS[SWITCHES] = {13, 12, 14, 27, 26};
Debouncer switches[SWITCHES] = {Debouncer(26, INPUT_PULLDOWN), Debouncer(27, INPUT_PULLDOWN),
                                Debouncer(14, INPUT_PULLDOWN), Debouncer(25, INPUT_PULLDOWN),
                                Debouncer(13, INPUT_PULLDOWN)};

Rules rules;
SwitchState target_state;
SwitchState state;
bool changed_state, started;

void clear() {
  for (int i = 0; i < SWITCHES; i++) {
    digitalWrite(LED_PINS[i], HIGH);
  }
}

SwitchState update_state() {
  uint32_t new_mask = 0;
  for (int i = 0; i < SWITCHES; i++) {
    new_mask |= ((switches[i].get_state() ? 1 : 0) << i);
  }
  if (state.mask != new_mask) changed_state = true;
  state.mask = new_mask;
  return state;
}

void generate_target_state() {
  do {
    target_state.mask = (esp_random() & SWITCHES_MASK);
  } while (rules.is_invalid(target_state));
  for (int i = 0; i < SWITCHES; i++) {
    digitalWrite(LED_PINS[i], target_state[i]);
  }
}

void start() {
  generate_target_state();
  changed_state = false;
  started = true;
}

void restart() { clear(); }

void on_manual_code(int code) { rules = generate_rules(code); }

void setup() {
  module.on_start(start);
  module.on_reset(restart);
  module.on_manual_code(on_manual_code);

  if (!module.setup()) ESP.restart();

  for (int i = 0; i < SWITCHES; i++) {
    pinMode(LED_PINS[i], OUTPUT);
  }

  clear();
}

void loop() {
  module.update();
  for (int i = 0; i < SWITCHES; i++) {
    switches[i].update();
  }
  update_state();
  if (module.get_state() != PuzzleModuleState::Started) {
    started = false;
    return;
  }
  if (!started) return;

  if (rules.is_invalid(state) && changed_state) {
    module.strike();
    changed_state = false;
  }
  if (state == target_state) module.solve();
}