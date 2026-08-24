#include <rules.h>

#include <numeric>
#include <random>
#include <set>
#include <vector>

std::vector<SwitchState> adjancency(SwitchState state) {
  std::vector<SwitchState> adj;
  for (int i = 0; i < SWITCHES; i++) {
    state.mask ^= (1 << i);
    adj.push_back(state);
    state.mask ^= (1 << i);
  }
  return adj;
}

bool is_connected(Rules rules) {
  std::vector<uint32_t> parent(1 << SWITCHES);
  std::vector<uint8_t> count(1 << SWITCHES, 1);
  std::iota(parent.begin(), parent.end(), 0);

  auto find = [&parent](uint32_t a) -> uint32_t {
    while (parent[a] != a) {
      a = parent[a];
    }
    return a;
  };

  auto join = [find, &parent, &count](SwitchState sa, SwitchState sb) -> void {
    uint32_t a = sa.mask, b = sb.mask;
    if ((a = find(a)) == (b = find(b))) return;
    if (count[a] < count[b]) std::swap(a, b);
    parent[b] = a;
    count[a] += count[b];
  };

  SwitchState valid_state;

  for (uint32_t mask = 0; mask < (1 << SWITCHES); mask++) {
    if (rules.is_invalid({mask})) {
      continue;
    }
    valid_state = {mask};
    for (auto adj : adjancency(valid_state)) {
      if (!rules.is_invalid(adj)) {
        join(valid_state, adj);
      }
    }
  }
  return count[find(valid_state.mask)] == (1 << SWITCHES) - INVALID_STATES;
}

Rules generate_rules(int code) {
  std::mt19937 rng(code);
  Rules rules;
  do {
    rules.invalid_states.clear();
    while (rules.invalid_states.size() < INVALID_STATES) {
      rules.invalid_states.insert({rng() & SWITCHES_MASK});
    }
  } while (!is_connected(rules));
  return rules;
}