#ifndef HEAL_EVENT_HPP
#define HEAL_EVENT_HPP

#include <string>

#include "event.hpp"

class HealEvent : public Event {
public:
  HealEvent(const std::string& target, int amount, int priority);

  int GetPriority() const override;
  bool CanApply(const GameState& state) const override;
  void Apply(GameState& state) const override;
  std::string Describe() const override;

private:
  std::string target_;
  int amount_;
  int priority_;
};

#endif  // HEAL_EVENT_HPP
