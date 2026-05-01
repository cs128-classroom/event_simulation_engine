#ifndef STATUS_EFFECT_EVENT_HPP
#define STATUS_EFFECT_EVENT_HPP

#include <string>

#include "event.hpp"

class StatusEffectEvent : public Event {
public:
  StatusEffectEvent(const std::string& target,
                    const std::string& status,
                    int priority);

  int GetPriority() const override;
  bool CanApply(const GameState& state) const override;
  void Apply(GameState& state) const override;
  std::string Describe() const override;

private:
  std::string target_;
  std::string status_;
  int priority_;
};

#endif  // STATUS_EFFECT_EVENT_HPP
