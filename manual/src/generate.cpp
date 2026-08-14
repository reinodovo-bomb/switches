#include <manual.h>
#include <rules.h>

#include <random>

manual::json generate_json_for_code(uint16_t code) {
  std::mt19937 rng(code);
  Rules rules = generate_rules(code);

  manual::json data = manual::init(MODULE_NAME, MODULE_NAME,
                                   "A yes or no choice isn’t too bad. Unfortunately you have to make five of them and "
                                   "any of them could be your last.",
                                   MANUAL_VERSION);

  std::vector<SwitchState> invalid_states;
  for (auto state : rules.invalid_states) invalid_states.push_back(state);
  std::shuffle(invalid_states.begin(), invalid_states.end(), rng);

  data["invalid_states"] = manual::json::array();
  for (auto state : invalid_states) {
    manual::json invalid_state = manual::json::array();
    for (int i = 0; i < SWITCHES; i++) invalid_state.push_back(state[i]);
    data["invalid_states"].push_back(invalid_state);
  }

  return data;
}

int main(int argc, char** argv) { manual::run(argc, argv, generate_json_for_code); }
