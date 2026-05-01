#ifndef DAMAGE_EVENT_HPP
#define DAMAGE_EVENT_HPP

#include <string>

#include "event.hpp"

class DamageEvent : public Event {
public:
  DamageEvent(const std::string& target, int amount, int priority);

  int GetPriority() const override;
  bool CanApply(const GameState& state) const override;
  void Apply(GameState& state) const override;
  std::string Describe() const override;

private:
  std::string target_;
  int amount_;
  int priority_;
};

#endif  // DAMAGE_EVENT_HPP
