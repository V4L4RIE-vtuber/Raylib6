#pragma once

#include "../config.hpp"
#include "IScene.hpp"
#include <bitset>
#include <cstddef>
#include <functional>
#include <vector>

using ComponentFlag = std::bitset<COMPONENT_COUNT>;

struct Entity {
  bool          Enabled;
  ComponentFlag Components;
};

struct Component {
  short Data[COMPONENT_SIZE];
};

struct System {
  unsigned short                                    Priority;
  bool                                              Enabled;
  ComponentFlag                                     RequiredComponents;
  std::function<void(long id, class ECSScene* ecs)> Effector;
};

struct GlobalSystem {
  unsigned short                           Priority;
  bool                                     Enabled;
  std::function<void(class ECSScene* ecs)> Effector;
};

struct EntityComponentView {
  friend class ECSScene;

private:
  Component*    _Start;
  ComponentFlag _EntityComponents;
  size_t        _Id;

  EntityComponentView(size_t id, Component* C, ComponentFlag F);

public:
  size_t     GetComponentId();
  bool       HasComponent(ComponentFlag flag);
  Component* GetComponent(ComponentFlag flag);
};

class ECSScene : public IScene {
private:
  std::vector<Entity>       _Entities;
  std::vector<Component>    _Components;
  std::vector<System>       _Systems;
  std::vector<GlobalSystem> _GlobalSystems;

public:
  void   SortSystems();
  size_t AddSystem(System system);
  size_t AddGlobalSystem(GlobalSystem system);
  void   EnableSystem(size_t systemId);
  void   EnableGlobalSystem(size_t globalSystemId);
  void   DisableSystem(size_t systemId);
  void   DisableGlobalSystem(size_t globalSystemId);

  size_t AddEntity(ComponentFlag flags);
  void   EnableEntity(size_t id);
  void   DisableEntity(size_t id);
  void   AddComponentsToEntity(size_t id, ComponentFlag flags);
  void   RemoveComponentsFromEntity(size_t id, ComponentFlag flags);

  EntityComponentView GetEntityComponentView(size_t id);

  void Tick();
};
