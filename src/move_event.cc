#include "move_event.hpp"

#include <string>

MoveEvent::MoveEvent(const std::string& target,
                     Position destination,
                     int priority):
    target_(target), destination_(destination), priority_(priority) {}

int MoveEvent::GetPriority() const { return priority_; }

bool MoveEvent::CanApply(const GameState& state) const {
  if (!state.EntityExists(target_) || state.IsBlocked(destination_)) {
    return false;
  }
  return !state.IsOccupied(destination_) ||
         state.GetPosition(target_) == destination_;
}

void MoveEvent::Apply(GameState& state) const {
  state.MoveEntity(target_, destination_);
}

std::string MoveEvent::Describe() const {
  return "Move " + target_ + " to (" + std::to_string(destination_.x) + ", " +
         std::to_string(destination_.y) + ")";
}
