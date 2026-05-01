#ifndef MOVE_EVENT_HPP
#define MOVE_EVENT_HPP

#include <string>

#include "event.hpp"
#include "game_state.hpp"

class MoveEvent : public Event {
public:
  MoveEvent(const std::string& target, Position destination, int priority);

  int GetPriority() const override;
  bool CanApply(const GameState& state) const override;
  void Apply(GameState& state) const override;
  std::string Describe() const override;

private:
  std::string target_;
  Position destination_;
  int priority_;
};

#endif  // MOVE_EVENT_HPP
