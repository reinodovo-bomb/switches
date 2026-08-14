#include <Arduino.h>

const int DEBOUNCE_TIME = 50;

struct Debouncer {
 private:
  int pin;
  bool state;
  bool last_state;
  unsigned long last_debounce_time;

 public:
  Debouncer(int);
  void update();
  bool get_state();
};

void Debouncer::update() {
  bool pressed = digitalRead(pin);
  if (pressed != last_state) last_debounce_time = millis();
  if (millis() - last_debounce_time > DEBOUNCE_TIME) state = pressed;
  last_state = pressed;
}

bool Debouncer::get_state() { return state; }

Debouncer::Debouncer(int pin) : pin(pin) { pinMode(pin, INPUT_PULLDOWN); }