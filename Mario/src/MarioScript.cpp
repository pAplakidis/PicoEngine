#include "MarioScript.h"

#include "Core/src/Scene.h"
#include "Core/src/Component/AnimatorComponent.h"
#include "Core/src/Component/SpriteRendererComponent.h"
#include "Core/src/Component/RigidBody2DComponent.h"

void MarioScript::Setup(PicoEngine::Entity entity)
{
}

void MarioScript::Loop(PicoEngine::Entity entity, float deltaTime)
{
  auto &rigidBody = entity.GetComponent<PicoEngine::RigidBody2DComponent>();
  auto &animator = entity.GetComponent<PicoEngine::AnimatorComponent>();

  // --------------------------------
  // 1. Horizontal input
  // --------------------------------

  float horizontal = 0.0f;
  if (PicoEngine::Input::IsKeyPressed(GLFW_KEY_A))
    horizontal -= 1.0f;
  if (PicoEngine::Input::IsKeyPressed(GLFW_KEY_D))
    horizontal += 1.0f;
  glm::vec2 velocity = rigidBody.GetVelocity();
  velocity.x = horizontal * MovementSpeed;

  // --------------------------------
  // 2. Jump input
  // --------------------------------

  const bool jumpHeld = PicoEngine::Input::IsKeyPressed(GLFW_KEY_W);
  const bool jumpPressed = jumpHeld && !m_WasJumpHeld;
  if (jumpPressed && rigidBody.IsGrounded())
  {
    velocity.y = JumpSpeed;
    rigidBody.SetGrounded(false); // Prevent another jump using stale grounded state before the next physics step.
  }
  m_WasJumpHeld = jumpHeld;
  rigidBody.SetVelocity(velocity);

  // --------------------------------
  // 3. Animation
  // --------------------------------

  if (!rigidBody.IsGrounded())
  {
    animator.Play("Jumping");
  }
  else if (horizontal != 0.0f)
  {
    animator.Play("Walking");
  }
  else
  {
    animator.Play("Idle");
  }

  // Preserve the last facing direction while idle.
  if (horizontal != 0.0f)
    animator.SetFlipX(horizontal < 0.0f);
}
