#ifndef GAME_STATE_HPP
#define GAME_STATE_HPP

#include <compare>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Position {
  int x = 0;
  int y = 0;

  bool operator==(const Position& other) const = default;
  auto operator<=>(const Position& other) const = default;
};

struct Entity {
  int health = 0;
  Position position;
  std::vector<std::string> statuses;
};

class GameState {
public:
  void AddBlockedPosition(Position position);
  bool IsBlocked(Position position) const;

  bool EntityExists(const std::string& name) const;
  bool IsAlive(const std::string& name) const;
  bool IsOccupied(Position position) const;

  void SpawnEntity(const std::string& name, int health, Position position);
  void DamageEntity(const std::string& name, int amount);
  void HealEntity(const std::string& name, int amount);
  void MoveEntity(const std::string& name, Position position);
  void AddStatusEffect(const std::string& name, const std::string& status);

  int GetHealth(const std::string& name) const;
  Position GetPosition(const std::string& name) const;
  std::vector<std::string> GetStatusEffects(const std::string& name) const;
  std::vector<std::string> GetEntityNames() const;

private:
  const Entity& GetEntityOrThrow(const std::string& name) const;
  Entity& GetEntityOrThrow(const std::string& name);

  std::map<std::string, Entity> entities_;
  std::set<Position> blocked_positions_;
};

#endif  // GAME_STATE_HPP
