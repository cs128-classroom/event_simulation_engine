#include "spawn_event.hpp"

#include <string>

SpawnEvent::SpawnEvent(const std::string& target,
                       int health,
                       Position position,
                       int priority):
    target_(target), health_(health), position_(position), priority_(priority) {}

int SpawnEvent::GetPriority() const { return priority_; }

bool SpawnEvent::CanApply(const GameState& state) const {
  return health_ > 0 && !state.EntityExists(target_) &&
         !state.IsBlocked(position_) && !state.IsOccupied(position_);
}

void SpawnEvent::Apply(GameState& state) const {
  state.SpawnEntity(target_, health_, position_);
}

std::string SpawnEvent::Describe() const {
  return "Spawn " + target_ + " at (" + std::to_string(position_.x) + ", " +
         std::to_string(position_.y) + ")";
}
