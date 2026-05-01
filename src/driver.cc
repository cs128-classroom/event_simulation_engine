#include <iostream>
#include <stdexcept>
#include <string>

#include "damage_event.hpp"
#include "event_queue.hpp"
#include "game_state.hpp"
#include "heal_event.hpp"
#include "move_event.hpp"
#include "spawn_event.hpp"
#include "status_effect_event.hpp"

void PrintEntity(const GameState& state, const std::string& name) {
  Position position = state.GetPosition(name);
  std::cout << name << ": health " << state.GetHealth(name) << " at ("
            << position.x << ", " << position.y << ")\n";
}

int main() {
  GameState state;
  state.SpawnEntity("hero", 20, Position{0, 0});
  state.AddBlockedPosition(Position{3, 3});

  EventQueue queue;

  try {
    queue.AddEvent(new DamageEvent("hero", 7, 2));
    queue.AddEvent(new HealEvent("hero", 3, 1));
    queue.AddEvent(new MoveEvent("hero", Position{1, 0}, 4));
    queue.AddEvent(new SpawnEvent("goblin", 8, Position{2, 0}, 5));
    queue.AddEvent(new StatusEffectEvent("hero", "shielded", 3));

    std::cout << "Pending events:\n" << queue.PreviewPending() << "\n\n";

    std::size_t applied = queue.ProcessAll(state);
    std::cout << "Applied " << applied << " events.\n";

    PrintEntity(state, "hero");
    PrintEntity(state, "goblin");
  } catch (const std::logic_error& error) {
    std::cout << "Finish EventQueue to run the full demo: " << error.what()
              << "\n";
  }

  return 0;
}
