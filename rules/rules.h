#pragma once
#include <cstdint>
#include <set>

#define SWITCHES 5
#define INVALID_STATES 10

const uint32_t SWITCHES_MASK = (1 << SWITCHES) - 1;

struct SwitchState {
  uint32_t mask;
  bool operator<(const SwitchState o) const { return mask < o.mask; }
  bool operator==(const SwitchState o) const { return mask == o.mask; }
  bool operator[](uint8_t i) const { return (mask >> i) & 1; }
};

struct Rules {
  std::set<SwitchState> invalid_states;
  bool is_invalid(const SwitchState s) const { return invalid_states.find(s) != invalid_states.end(); }
};

Rules generate_rules(int code);