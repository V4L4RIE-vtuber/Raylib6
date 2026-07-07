#include "framework/ECS.hpp"
#include "framework/Game.hpp"

struct Player {};

int main() {
  ECSScene ecs;
  ecs.SortSystems();
  return Game().Run(GameConfig{"Title", {720, 720}, 60, &ecs});
}
