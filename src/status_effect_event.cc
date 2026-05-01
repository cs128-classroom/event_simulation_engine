#include "status_effect_event.hpp"

#include "game_state.hpp"

StatusEffectEvent::StatusEffectEvent(const std::string& target,
                                     const std::string& status,
                                     int priority):
    target_(target), status_(status), priority_(priority) {}

int StatusEffectEvent::GetPriority() const { return priority_; }

bool StatusEffectEvent::CanApply(const GameState& state) const {
  return state.EntityExists(target_) && state.IsAlive(target_);
}

void StatusEffectEvent::Apply(GameState& state) const {
  state.AddStatusEffect(target_, status_);
}

std::string StatusEffectEvent::Describe() const {
  return "Apply " + status_ + " to " + target_;
}
