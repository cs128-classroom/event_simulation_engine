#include "heal_event.hpp"

#include <string>

#include "game_state.hpp"

HealEvent::HealEvent(const std::string& target, int amount, int priority):
    target_(target), amount_(amount), priority_(priority) {}

int HealEvent::GetPriority() const { return priority_; }

bool HealEvent::CanApply(const GameState& state) const {
  return amount_ > 0 && state.EntityExists(target_) && state.IsAlive(target_);
}

void HealEvent::Apply(GameState& state) const {
  state.HealEntity(target_, amount_);
}

std::string HealEvent::Describe() const {
  return "Heal " + target_ + " for " + std::to_string(amount_);
}
