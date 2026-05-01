#ifndef SPAWN_EVENT_HPP
#define SPAWN_EVENT_HPP

#include <string>

#include "event.hpp"
#include "game_state.hpp"

class SpawnEvent : public Event {
public:
  SpawnEvent(const std::string& target,
             int health,
             Position position,
             int priority);

  int GetPriority() const override;
  bool CanApply(const GameState& state) const override;
  void Apply(GameState& state) const override;
  std::string Describe() const override;

private:
  std::string target_;
  int health_;
  Position position_;
  int priority_;
};

#endif  // SPAWN_EVENT_HPP
