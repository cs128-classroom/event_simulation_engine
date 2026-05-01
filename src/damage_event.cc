#include "damage_event.hpp"

#include <string>

#include "game_state.hpp"

DamageEvent::DamageEvent(const std::string& target, int amount, int priority):
    target_(target), amount_(amount), priority_(priority) {}

int DamageEvent::GetPriority() const { return priority_; }

bool DamageEvent::CanApply(const GameState& state) const {
  return amount_ > 0 && state.EntityExists(target_) && state.IsAlive(target_);
}

void DamageEvent::Apply(GameState& state) const {
  state.DamageEntity(target_, amount_);
}

std::string DamageEvent::Describe() const {
  return "Damage " + target_ + " for " + std::to_string(amount_);
}
