#pragma once

#include <array>
#include <memory>
#include <cmath>

#include <glm/glm.hpp>

#include "PicoEngine.h"

class MarioScript : public PicoEngine::ScriptableEntity
{
public:
  static constexpr const char *ScriptName = "MarioScript";

  // custom methods
  void Die(PicoEngine::Entity entity);

protected:
  void OnCreate() override;
  void OnUpdate(float deltaTime) override;

private:
  bool m_WasJumpHeld = false;
  static constexpr float JumpSpeed = 12.0f;
  static constexpr float MovementSpeed = 3.0f;

  bool m_IsDying = false;
};
