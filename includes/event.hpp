#ifndef EVENT_HPP
#define EVENT_HPP

#include <string>

class GameState;

class Event {
public:
  virtual ~Event() = default;

  virtual int GetPriority() const = 0;
  virtual bool CanApply(const GameState& state) const = 0;
  virtual void Apply(GameState& state) const = 0;
  virtual std::string Describe() const = 0;
};

#endif  // EVENT_HPP
