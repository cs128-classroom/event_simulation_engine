// clang-format off
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//  Written By : <Your Name>                  Environment : ubuntu:bionic               //
//  Date ......: <00/00/00>                      Compiler ...: clang-10                    //
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
// clang-format on
/////////////////////////////////////////////////////////////////////////////////////////////
//                             Framework Set-up //
/////////////////////////////////////////////////////////////////////////////////////////////
#ifndef CATCH_CONFIG_MAIN
#  define CATCH_CONFIG_MAIN
#endif
#include "catch.hpp"
/////////////////////////////////////////////////////////////////////////////////////////////
//                                 Includes //
/////////////////////////////////////////////////////////////////////////////////////////////
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "damage_event.hpp"
#include "event.hpp"
#include "event_queue.hpp"
#include "game_state.hpp"
#include "heal_event.hpp"
#include "move_event.hpp"
#include "spawn_event.hpp"
#include "status_effect_event.hpp"

/////////////////////////////////////////////////////////////////////////////////////////////
//                             Helpers/Constants //
/////////////////////////////////////////////////////////////////////////////////////////////

class RecordingEvent : public Event {
public:
  RecordingEvent(std::string description,
                 int priority,
                 bool can_apply,
                 std::vector<std::string>* apply_log = nullptr,
                 int* destructor_count = nullptr,
                 int* apply_count = nullptr):
      description_(description),
      priority_(priority),
      can_apply_(can_apply),
      apply_log_(apply_log),
      destructor_count_(destructor_count),
      apply_count_(apply_count) {}

  ~RecordingEvent() override {
    if (destructor_count_ != nullptr) {
      ++(*destructor_count_);
    }
  }

  int GetPriority() const override { return priority_; }

  bool CanApply(const GameState& state) const override {
    (void)state;
    return can_apply_;
  }

  void Apply(GameState& state) const override {
    (void)state;
    if (apply_log_ != nullptr) {
      apply_log_->push_back(description_);
    }
    if (apply_count_ != nullptr) {
      ++(*apply_count_);
    }
  }

  std::string Describe() const override { return description_; }

private:
  std::string description_;
  int priority_;
  bool can_apply_;
  std::vector<std::string>* apply_log_;
  int* destructor_count_;
  int* apply_count_;
};

class TeleportEvent : public Event {
public:
  TeleportEvent(std::string target, Position destination, int priority):
      target_(target), destination_(destination), priority_(priority) {}

  int GetPriority() const override { return priority_; }

  bool CanApply(const GameState& state) const override {
    return state.EntityExists(target_) && state.IsAlive(target_) &&
           !state.IsBlocked(destination_);
  }

  void Apply(GameState& state) const override {
    state.MoveEntity(target_, destination_);
  }

  std::string Describe() const override {
    return "Teleport " + target_;
  }

private:
  std::string target_;
  Position destination_;
  int priority_;
};

std::string ReadSourceFile(const std::string& path) {
  std::ifstream file(path);
  REQUIRE(file.is_open());
  return std::string(std::istreambuf_iterator<char>(file),
                     std::istreambuf_iterator<char>());
}

/////////////////////////////////////////////////////////////////////////////////////////////
//                                Test Cases //
/////////////////////////////////////////////////////////////////////////////////////////////

TEST_CASE("EventQueue exposes the expected ownership traits", "[api]") {
  REQUIRE(std::has_virtual_destructor<Event>::value);
  REQUIRE_FALSE(std::is_copy_constructible<EventQueue>::value);
  REQUIRE_FALSE(std::is_copy_assignable<EventQueue>::value);
}

TEST_CASE("AddEvent rejects null event pointers", "[event_queue]") {
  EventQueue queue;

  REQUIRE_THROWS_AS(queue.AddEvent(nullptr), std::invalid_argument);
  REQUIRE(queue.GetSize() == 0);
}

TEST_CASE("PreviewPending uses each event's Describe override",
          "[event_queue]") {
  EventQueue queue;
  queue.AddEvent(new RecordingEvent("alpha", 3, true));
  queue.AddEvent(new RecordingEvent("beta", 8, true));

  REQUIRE(queue.PreviewPending() == "[priority 3] alpha\n[priority 8] beta");
  REQUIRE(queue.GetSize() == 2);
}

TEST_CASE("ProcessNext chooses highest priority and preserves tie order",
          "[event_queue]") {
  GameState state;
  EventQueue queue;
  std::vector<std::string> log;

  queue.AddEvent(new RecordingEvent("low", 1, true, &log));
  queue.AddEvent(new RecordingEvent("first high", 5, true, &log));
  queue.AddEvent(new RecordingEvent("second high", 5, true, &log));

  REQUIRE(queue.ProcessNext(state));
  const std::vector<std::string> expected_first = {"first high"};
  REQUIRE(log == expected_first);
  REQUIRE(queue.GetSize() == 2);

  REQUIRE(queue.ProcessNext(state));
  const std::vector<std::string> expected_second = {"first high",
                                                   "second high"};
  REQUIRE(log == expected_second);
  REQUIRE(queue.GetSize() == 1);
}

TEST_CASE("Invalid events are removed, deleted, and not applied",
          "[event_queue]") {
  GameState state;
  EventQueue queue;
  int destructor_count = 0;
  int apply_count = 0;

  queue.AddEvent(new RecordingEvent("invalid", 10, false, nullptr,
                                    &destructor_count, &apply_count));

  REQUIRE_FALSE(queue.ProcessNext(state));
  REQUIRE(queue.GetSize() == 0);
  REQUIRE(destructor_count == 1);
  REQUIRE(apply_count == 0);
}

TEST_CASE("DiscardInvalid deletes only events that cannot apply",
          "[event_queue]") {
  GameState state;
  int destructor_count = 0;
  EventQueue queue;

  queue.AddEvent(
      new RecordingEvent("valid", 1, true, nullptr, &destructor_count));
  queue.AddEvent(
      new RecordingEvent("invalid", 2, false, nullptr, &destructor_count));

  REQUIRE(queue.DiscardInvalid(state) == 1);
  REQUIRE(queue.GetSize() == 1);
  REQUIRE(destructor_count == 1);
}

TEST_CASE("ProcessAll processes valid events and deletes every event",
          "[event_queue]") {
  GameState state;
  EventQueue queue;
  std::vector<std::string> log;
  int destructor_count = 0;

  queue.AddEvent(
      new RecordingEvent("one", 1, true, &log, &destructor_count));
  queue.AddEvent(
      new RecordingEvent("two", 3, true, &log, &destructor_count));
  queue.AddEvent(
      new RecordingEvent("bad", 2, false, &log, &destructor_count));

  REQUIRE(queue.ProcessAll(state) == 2);
  const std::vector<std::string> expected_log = {"two", "one"};
  REQUIRE(log == expected_log);
  REQUIRE(queue.GetSize() == 0);
  REQUIRE(destructor_count == 3);
}

TEST_CASE("EventQueue destructor deletes pending owned events",
          "[event_queue]") {
  int destructor_count = 0;

  {
    EventQueue queue;
    queue.AddEvent(
        new RecordingEvent("one", 1, true, nullptr, &destructor_count));
    queue.AddEvent(
        new RecordingEvent("two", 2, true, nullptr, &destructor_count));
  }

  REQUIRE(destructor_count == 2);
}

TEST_CASE("Provided event types mutate GameState through the Event interface",
          "[events]") {
  GameState state;
  state.SpawnEntity("hero", 10, Position{0, 0});

  EventQueue queue;
  queue.AddEvent(new DamageEvent("hero", 3, 2));
  queue.AddEvent(new HealEvent("hero", 5, 1));
  queue.AddEvent(new MoveEvent("hero", Position{1, 0}, 4));
  queue.AddEvent(new StatusEffectEvent("hero", "burning", 3));
  queue.AddEvent(new SpawnEvent("enemy", 6, Position{2, 0}, 5));

  REQUIRE(queue.ProcessAll(state) == 5);
  REQUIRE(state.EntityExists("enemy"));
  REQUIRE(state.GetHealth("hero") == 12);
  const Position expected_position{1, 0};
  const std::vector<std::string> expected_statuses = {"burning"};
  REQUIRE(state.GetPosition("hero") == expected_position);
  REQUIRE(state.GetStatusEffects("hero") == expected_statuses);
}

TEST_CASE("EventQueue works with a derived event unknown to the starter code",
          "[event_queue]") {
  GameState state;
  state.SpawnEntity("hero", 10, Position{0, 0});

  EventQueue queue;
  queue.AddEvent(new TeleportEvent("hero", Position{4, 4}, 7));

  REQUIRE(queue.ProcessNext(state));
  const Position expected_position{4, 4};
  REQUIRE(state.GetPosition("hero") == expected_position);
}

TEST_CASE("EventQueue implementation does not branch on concrete event types",
          "[static]") {
  const std::string implementation = ReadSourceFile("src/event_queue.cc") +
                                     ReadSourceFile("includes/event_queue.hpp");
  const std::vector<std::string> banned_tokens = {
      "dynamic_cast",       "typeid",     "DamageEvent",
      "HealEvent",          "MoveEvent",  "SpawnEvent",
      "StatusEffectEvent"};

  for (const std::string& token : banned_tokens) {
    INFO("Banned token: " << token);
    REQUIRE(implementation.find(token) == std::string::npos);
  }
}

/////////////////////////////////////////////////////////////////////////////////////////////
