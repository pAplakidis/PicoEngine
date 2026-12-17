#include "Scene.h"

#include <algorithm>

#include "Component/TagComponent.h"
#include "Component/TransformComponent.h"
#include "Component/SpriteRendererComponent.h"
#include "Component/ScriptComponent.h"

namespace PicoEngine
{
  Entity Scene::CreateEntity(const std::string &name)
  {
    Entity entity{m_Registry.create(), this};
    entity.AddComponent<TransformComponent>();
    entity.AddComponent<TagComponent>(name.empty() ? "Entity" : name);
    return entity;
  }

  void Scene::DestroyEntity(Entity entity) {}

  void Scene::OnUpdate(float deltaTime)
  {
    // 1. Update gameplay scripts
    auto view = m_Registry.view<ScriptComponent>();
    for (auto entityHandle : view)
    {
      auto &script = view.get<ScriptComponent>(entityHandle);
      if (!script.IsBound())
        continue;

      if (!script.m_Instance)
      {
        script.m_Instance = script.m_Factory();
        script.m_Instance->m_Entity = Entity(entityHandle, this);
        script.m_Instance->OnCreate();
      }
      script.m_Instance->OnUpdate(deltaTime);
    }

    // 2. Fixed-step physics
    // Avoid simulating huge time gaps after pauses/debugging.
    m_PhysicsAccumulator += std::clamp(deltaTime, 0.0f, 0.25f);

    while (m_PhysicsAccumulator >= FixedTimeStep)
    {
      m_PhysicsWorld.Update(m_Registry, m_CollisionSystem, FixedTimeStep);
      m_PhysicsAccumulator -= FixedTimeStep;
    }

    // 3. Animation
    m_AnimationSystem.Update(m_Registry, deltaTime);

    // 4. Refresh collision contacts
    m_CollisionSystem.Update(m_Registry);
  }

  void Scene::Render(Renderer2D &renderer2D)
  {
    for (auto entity : m_Registry.view<TransformComponent, SpriteRendererComponent>())
    {
      auto [transform, sprite] = m_Registry.get<TransformComponent, SpriteRendererComponent>(entity);
      if (sprite.HasSubTexture())
      {
        renderer2D.DrawQuad(transform.GetTransform(), *sprite.GetSubTexture(), sprite.GetFlipX(), sprite.GetFlipY());
      }
      else if (sprite.GetTexture())
      {
        renderer2D.DrawQuad(transform.GetTransform(), *sprite.GetTexture());
      }
    }
  }

  void Scene::OnRuntimeStop()
  {
    auto view = m_Registry.view<ScriptComponent>();
    for (auto handle : view)
    {
      auto &script = view.get<ScriptComponent>(handle);
      script.m_Instance.reset();
    }
  }

  void Scene::RenderCollisionDebug(Renderer2D &renderer, const RendererDebugSettings &settings)
  {
    if (!settings.ShowColliders)
      return;

    auto view = m_Registry.view<TransformComponent, BoxCollider2DComponent>();
    const auto &contacts = m_CollisionSystem.GetContacts();
    for (auto entity : view)
    {
      const auto &transform = view.get<TransformComponent>(entity);
      const auto &collider = view.get<BoxCollider2DComponent>(entity);
      const AABB bounds = CalculateAABB(transform, collider);

      bool isColliding = false;
      bool isTouching = false;

      // Determine whether this collider has active contacts
      if (settings.ShowCollisionContacts)
      {
        for (const auto &contact : contacts)
        {
          if (contact.EntityA != entity && contact.EntityB != entity)
            continue;

          isColliding |= contact.Manifold.IsColliding;
          isTouching |= contact.Manifold.IsTouching;
        }
      }

      Vec4 color{0.2f, 0.9f, 0.4f, 1.0f};

      if (isColliding)
        color = Vec4{1.0f, 0.2f, 0.2f, 1.0f};
      else if (isTouching)
        color = Vec4{1.0f, 0.85f, 0.2f, 1.0f};

      renderer.DrawAABB(bounds, color);
    }
  }
}
