#pragma once

#include <array>
#include <memory>
#include <cmath>

#include <glm/glm.hpp>

#include "PicoEngine.h"

class MarioScript
{
public:
  explicit MarioScript()
  {
  }

  void Setup(PicoEngine::Entity entity);
  void Loop(PicoEngine::Entity entity, float deltaTime);

  // custom methods
  void Die(PicoEngine::Entity entity);

private:
  bool m_WasJumpHeld = false;
  static constexpr float JumpSpeed = 12.0f;
  static constexpr float MovementSpeed = 3.0f;

  bool m_IsDying = false;
};
