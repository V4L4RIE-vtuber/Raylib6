#include "ECS.hpp"
#include "src/config.hpp"
#include <algorithm>
#include <bitset>

EntityComponentView::EntityComponentView(
    size_t id, Component* C, ComponentFlag F
) {
  this->_Id               = id;
  this->_Start            = C;
  this->_EntityComponents = F;
}

size_t EntityComponentView::GetComponentId() {
  return this->_Id;
}

bool EntityComponentView::HasComponent(
    ComponentFlag flags
) {
  return (flags & this->_EntityComponents) == flags;
}

Component* EntityComponentView::GetComponent(
    ComponentFlag flags
) {
  size_t index = flags._Find_first();
  if (index >= COMPONENT_COUNT || index < 0) {
    return nullptr;
  }
  return this->_Start + index;
}

void ECSScene::AddSystem(
    System system
) {
  this->_Systems.push_back(system);
}

void ECSScene::SortSystems() {
  std::sort(this->_Systems.begin(), this->_Systems.end(), [](System const& a, System const& b) {
    return a.Priority < b.Priority;
  });
}

size_t ECSScene::AddEntity(
    ComponentFlag flags
) {
  this->_Components.resize(this->_Components.size() + COMPONENT_COUNT);
  this->_Entities.push_back({true, flags});
  return this->_Entities.size() - 1;
}

void ECSScene::EnableEntity(
    size_t id
) {
  this->_Entities[id].Enabled = true;
}

void ECSScene::DisableEntity(
    size_t id
) {
  this->_Entities[id].Enabled = false;
}

EntityComponentView ECSScene::GetEntityComponentView(
    size_t id
) {
  return EntityComponentView(id, &this->_Components[id], this->_Entities[id].Components);
}

void ECSScene::AddComponentsToEntity(
    size_t id, ComponentFlag flags
) {
  this->_Entities[id].Components |= flags;
}

void ECSScene::RemoveComponentsFromEntity(
    size_t id, ComponentFlag flags
) {
  this->_Entities[id].Components &= ~flags;
}

void ECSScene::Tick() {

  for (auto system : this->_Systems) {
    if (!system.Enabled) {
      continue;
    }

    size_t id = -1;

    for (auto entity : this->_Entities) {
      id++;
      if (!entity.Enabled) {
        continue;
      }

      if ((entity.Components & system.RequiredComponents) != system.RequiredComponents) {
        continue;
      }

      system.Effector(id, this);
    }
  }
}