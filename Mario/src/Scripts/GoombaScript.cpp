#include "GoombaScript.h"

#include "EnemyComponent.h"

#include <cmath>

void GoombaScript::Setup(PicoEngine::Entity entity)
{
  auto &transform =
      entity.GetComponent<PicoEngine::TransformComponent>();

  auto &rigidBody =
      entity.GetComponent<PicoEngine::RigidBody2DComponent>();

  m_StartX = transform.GetPosition().x;
  m_Direction = -1.0f;

  // Start walking left.
  auto velocity = rigidBody.GetVelocity();
  velocity.x = m_Direction * MovementSpeed;
  rigidBody.SetVelocity(velocity);
}

void GoombaScript::Loop(PicoEngine::Entity entity, float deltaTime)
{
  const auto &enemy = entity.GetComponent<EnemyComponent>();

  if (enemy.IsDefeated)
    return;

  auto &transform = entity.GetComponent<PicoEngine::TransformComponent>();
  auto &rigidBody = entity.GetComponent<PicoEngine::RigidBody2DComponent>();

  const float x = transform.GetPosition().x;
  glm::vec2 velocity = rigidBody.GetVelocity();

  const float minX = m_StartX - PatrolDistance;
  const float maxX = m_StartX + PatrolDistance;

  // 1. Check patrol boundaries.
  const bool reachedLeftBoundary = m_Direction < 0.0f && x <= minX;

  const bool reachedRightBoundary = m_Direction > 0.0f && x >= maxX;

  // 2. Check if physics stopped horizontal movement.
  const bool hitWall = std::abs(velocity.x) < 0.001f;

  // 3. Reverse direction if necessary.
  if (reachedLeftBoundary || reachedRightBoundary || hitWall)
  {
    m_Direction *= -1.0f;
  }

  // 4. Apply horizontal movement.
  velocity.x = m_Direction * MovementSpeed;

  rigidBody.SetVelocity(velocity);

  auto &animator = entity.GetComponent<PicoEngine::AnimatorComponent>();
  animator.SetFlipX(m_Direction < 0.0f);
}

void GoombaScript::Die(PicoEngine::Entity entity)
{
  auto &enemy = entity.GetComponent<EnemyComponent>();

  if (enemy.IsDefeated)
    return;

  enemy.IsDefeated = true;

  auto &rigidBody = entity.GetComponent<PicoEngine::RigidBody2DComponent>();
  auto &animator = entity.GetComponent<PicoEngine::AnimatorComponent>();
  auto &collider = entity.GetComponent<PicoEngine::BoxCollider2DComponent>();

  // Stop movement and gravity.
  rigidBody.SetVelocity({0.0f, 0.0f});
  rigidBody.SetGravityScale(0.0f);
  rigidBody.SetBodyType(PicoEngine::BodyType::Static);

  // Allow Mario to pass through the defeated enemy.
  collider.SetIsTrigger(true);

  animator.Play("Squashed");
}
