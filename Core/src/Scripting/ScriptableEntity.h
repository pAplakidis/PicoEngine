#pragma once

#include "Entity.h"

namespace PicoEngine
{
  class ScriptableEntity : public Entity
  {
  public:
    virtual ~ScriptableEntity() = default;

  protected:
    virtual void OnCreate() {}
    virtual void OnUpdate(float deltaTime) {}

    template <typename T>
    T &GetComponent() { return m_Entity.GetComponent<T>(); }

    Entity GetEntity() { return m_Entity; }

    Scene &GetScene() { return m_Entity.GetScene(); }

  private:
    Entity m_Entity;

    friend class Scene;
  };
}
