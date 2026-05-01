#ifndef EVENT_QUEUE_HPP
#define EVENT_QUEUE_HPP

#include <cstddef>
#include <string>
#include <vector>

#include "event.hpp"

class GameState;

class EventQueue {
public:
  EventQueue() = default;
  ~EventQueue();

  EventQueue(const EventQueue& other) = delete;
  EventQueue& operator=(const EventQueue& other) = delete;

  void AddEvent(Event* event);
  std::size_t GetSize() const;
  std::string PreviewPending() const;
  std::size_t DiscardInvalid(const GameState& state);
  bool ProcessNext(GameState& state);
  std::size_t ProcessAll(GameState& state);

private:
  std::vector<Event*> events_;
};

#endif  // EVENT_QUEUE_HPP
