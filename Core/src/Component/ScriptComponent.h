#pragma once

#include <memory>
#include <string>
#include <type_traits>
#include <stdexcept>

#include "Scripting/ScriptableEntity.h"

namespace PicoEngine
{
  class ScriptComponent
  {
  public:
    using ScriptFactory = std::unique_ptr<ScriptableEntity> (*)();

    template <typename T>
    void Bind()
    {
      static_assert(std::is_base_of_v<ScriptableEntity, T>, "Script must inherit from ScriptableEntity");
      static_assert(std::is_default_constructible_v<T>, "Script must be default constructible");

      if (m_Instance)
        throw std::logic_error("Cannot rebind an active script");

      m_ScriptName = T::ScriptName;

      m_Factory = []() -> std::unique_ptr<ScriptableEntity>
      {
        return std::make_unique<T>();
      };
    }

    bool IsBound() const
    {
      return m_Factory != nullptr;
    }

    const std::string &GetScriptName() const
    {
      return m_ScriptName;
    }

  private:
    std::string m_ScriptName;

    ScriptFactory m_Factory = nullptr;
    std::unique_ptr<ScriptableEntity> m_Instance;

    friend class Scene;
  };
}