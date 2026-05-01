#include "game_state.hpp"

#include <algorithm>
#include <stdexcept>

void GameState::AddBlockedPosition(Position position) {
  blocked_positions_.insert(position);
}

bool GameState::IsBlocked(Position position) const {
  return blocked_positions_.contains(position);
}

bool GameState::EntityExists(const std::string& name) const {
  return entities_.contains(name);
}

bool GameState::IsAlive(const std::string& name) const {
  if (!EntityExists(name)) {
    return false;
  }
  return entities_.at(name).health > 0;
}

bool GameState::IsOccupied(Position position) const {
  for (const auto& entry : entities_) {
    if (entry.second.position == position) {
      return true;
    }
  }
  return false;
}

void GameState::SpawnEntity(const std::string& name,
                            int health,
                            Position position) {
  if (EntityExists(name)) {
    throw std::invalid_argument("Entity already exists.");
  }
  if (health <= 0) {
    throw std::invalid_argument("Entity health must be positive.");
  }
  if (IsBlocked(position) || IsOccupied(position)) {
    throw std::invalid_argument("Spawn position is unavailable.");
  }
  entities_[name] = Entity{health, position, {}};
}

void GameState::DamageEntity(const std::string& name, int amount) {
  if (amount <= 0) {
    throw std::invalid_argument("Damage amount must be positive.");
  }
  Entity& entity = GetEntityOrThrow(name);
  entity.health = std::max(0, entity.health - amount);
}

void GameState::HealEntity(const std::string& name, int amount) {
  if (amount <= 0) {
    throw std::invalid_argument("Heal amount must be positive.");
  }
  Entity& entity = GetEntityOrThrow(name);
  entity.health += amount;
}

void GameState::MoveEntity(const std::string& name, Position position) {
  Entity& entity = GetEntityOrThrow(name);
  if (IsBlocked(position)) {
    throw std::invalid_argument("Destination is blocked.");
  }
  if (IsOccupied(position) && entity.position != position) {
    throw std::invalid_argument("Destination is occupied.");
  }
  entity.position = position;
}

void GameState::AddStatusEffect(const std::string& name,
                                const std::string& status) {
  GetEntityOrThrow(name).statuses.push_back(status);
}

int GameState::GetHealth(const std::string& name) const {
  return GetEntityOrThrow(name).health;
}

Position GameState::GetPosition(const std::string& name) const {
  return GetEntityOrThrow(name).position;
}

std::vector<std::string> GameState::GetStatusEffects(
    const std::string& name) const {
  return GetEntityOrThrow(name).statuses;
}

std::vector<std::string> GameState::GetEntityNames() const {
  std::vector<std::string> names;
  for (const auto& entry : entities_) {
    names.push_back(entry.first);
  }
  return names;
}

const Entity& GameState::GetEntityOrThrow(const std::string& name) const {
  if (!EntityExists(name)) {
    throw std::invalid_argument("Entity does not exist.");
  }
  return entities_.at(name);
}

Entity& GameState::GetEntityOrThrow(const std::string& name) {
  if (!EntityExists(name)) {
    throw std::invalid_argument("Entity does not exist.");
  }
  return entities_.at(name);
}
