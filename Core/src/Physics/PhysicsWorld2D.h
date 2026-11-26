#pragma once

#include <entt/entt.hpp>

#include "Systems/CollisionSystem2D.h"

namespace PicoEngine
{
  class PhysicsWorld2D
  {
  public:
    void Update(entt::registry &registry, CollisionSystem2D &collisionSystem, float dt);

  private:
    glm::vec2 m_Gravity{0.0f, -22.0f};
    bool CheckGrounded(entt::registry &registry, CollisionSystem2D &collisionSystem, entt::entity entity) const;
    void MoveBody(entt::registry &registry, CollisionSystem2D &collisionSystem, entt::entity entity, float dt);
  };
}
