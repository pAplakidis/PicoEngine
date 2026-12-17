#pragma once

#include "PicoEngine.h"

class GoombaScript
{
public:
  void Setup(PicoEngine::Entity entity);
  void Loop(PicoEngine::Entity entity, float deltaTime);

  static void Die(PicoEngine::Entity entity);

private:
  static constexpr float MovementSpeed = 1.5f;
  static constexpr float PatrolDistance = 4.0f;

  float m_StartX = 0.0f;
  float m_Direction = -1.0f;
};
