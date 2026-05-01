#include "event_queue.hpp"

#include <stdexcept>

EventQueue::~EventQueue() {
  // TODO: delete every pending Event pointer.
}

void EventQueue::AddEvent(Event* event) {
  if (event == nullptr) {
    throw std::invalid_argument("Cannot add a null event.");
  }
  // TODO: take ownership of event and store it in the queue.
  // Starter-only cleanup so unfinished test runs do not leak this pointer.
  // Replace the rest of this function with storage logic.
  delete event;
  throw std::logic_error("AddEvent is not implemented yet.");
}

std::size_t EventQueue::GetSize() const {
  // TODO: return the number of pending events.
  return 0;
}

std::string EventQueue::PreviewPending() const {
  // TODO: call Describe() and GetPriority() through Event pointers.
  return "";
}

std::size_t EventQueue::DiscardInvalid(const GameState& state) {
  (void)state;
  // TODO: remove and delete every event whose CanApply(state) is false.
  return 0;
}

bool EventQueue::ProcessNext(GameState& state) {
  (void)state;
  // TODO: process the highest-priority pending event.
  return false;
}

std::size_t EventQueue::ProcessAll(GameState& state) {
  (void)state;
  // TODO: repeatedly call ProcessNext until the queue is empty.
  return 0;
}
