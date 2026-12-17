#include "MarioScript.h"

#include "EnemyComponent.h"
#include "GoombaScript.h"
#include "KoopaScript.h"

void MarioScript::Setup(PicoEngine::Entity entity)
{
  m_IsDying = false;
}

void MarioScript::Loop(PicoEngine::Entity entity, float deltaTime)
{
  if (m_IsDying)
    return;

  auto &rigidBody = entity.GetComponent<PicoEngine::RigidBody2DComponent>();
  auto &animator = entity.GetComponent<PicoEngine::AnimatorComponent>();

  // check collision with enemies
  auto &scene = entity.GetScene();
  const auto &contacts = scene.GetCollisionSystem().GetContacts();

  for (const auto &contact : contacts)
  {
    if (!contact.Manifold.IsTouching)
      continue;

    entt::entity otherHandle;
    glm::vec2 normal;

    // Normalize contact orientation so the normal
    // always points from Mario towards the other entity.
    if (contact.EntityA == entity.GetHandle())
    {
      otherHandle = contact.EntityB;
      normal = contact.Manifold.Normal;
    }
    else if (contact.EntityB == entity.GetHandle())
    {
      otherHandle = contact.EntityA;
      normal = -contact.Manifold.Normal;
    }
    else
    {
      continue;
    }

    PicoEngine::Entity otherEntity(otherHandle, &scene);

    if (!otherEntity.HasComponent<EnemyComponent>())
      continue;

    const auto &enemy = otherEntity.GetComponent<EnemyComponent>();

    const bool isContactFromAbove = normal.y < -0.5f;

    // Defeated enemies are harmless.
    if (enemy.IsDefeated)
    {
      // Use defeated Koopas as trampolines.
      if (enemy.Type == EnemyType::KoopaTroopa &&
          isContactFromAbove &&
          rigidBody.GetVelocity().y <= 0.0f)
      {
        glm::vec2 velocity = rigidBody.GetVelocity();
        velocity.y = JumpSpeed * 1.4f;

        rigidBody.SetVelocity(velocity);
        rigidBody.SetGrounded(false);

        animator.Play("Jumping");

        return;
      }

      continue;
    }

    const bool isFalling = rigidBody.GetVelocity().y < 0.0f;

    // Successful Goomba stomp.
    if ((enemy.Type == EnemyType::Goomba || enemy.Type == EnemyType::KoopaTroopa) && isFalling && isContactFromAbove)
    {
      if (enemy.Type == EnemyType::Goomba)
        GoombaScript::Die(otherEntity);
      else if (enemy.Type == EnemyType::KoopaTroopa)
        KoopaScript::Die(otherEntity);

      // Bounce Mario upwards.
      glm::vec2 velocity = rigidBody.GetVelocity();
      velocity.y = JumpSpeed * 0.5f;

      rigidBody.SetVelocity(velocity);
      rigidBody.SetGrounded(false);

      animator.Play("Jumping");

      return;
    }

    // Any other contact with a living enemy is lethal.
    Die(entity);
    return;
  }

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

void MarioScript::Die(PicoEngine::Entity entity)
{
  if (m_IsDying)
    return;

  m_IsDying = true;

  auto &rigidBody = entity.GetComponent<PicoEngine::RigidBody2DComponent>();
  auto &animator = entity.GetComponent<PicoEngine::AnimatorComponent>();
  auto &collider = entity.GetComponent<PicoEngine::BoxCollider2DComponent>();

  rigidBody.SetVelocity({0.0f, JumpSpeed * 0.5f});
  rigidBody.SetGrounded(false);

  collider.SetIsTrigger(true);

  animator.Play("Death");
}
