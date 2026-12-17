#pragma once

#include "PicoEngine.h"

#include <array>
#include <cmath>
#include <imgui/imgui.h>

#include "TileSet.h"
#include "TileMap.h"
#include "EnemyComponent.h"

#include "Scripts/MarioScript.h"
#include "Scripts/GoombaScript.h"
#include "Scripts/KoopaScript.h"

// TODO: add player and enemies spawns here
static constexpr const char *Level1Map =
    "................................................................\n"
    "................................................................\n"
    "................................................................\n"
    "................................................................\n"
    ".............B?B?B..........................B??B................\n"
    "............................LR..................................\n"
    "............................lr..................................\n"
    "TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT\n"
    "GGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGGG\n";

class GameLayer : public PicoEngine::Layer
{
public:
  GameLayer();

  void OnAttach() override;
  void OnDetach() override;

  void OnUpdate(float deltaTime) override;
  void OnRender() override;
  void OnImGuiRender() override;
  void OnEvent(PicoEngine::Event &event) override;

private:
  PicoEngine::Renderer2D &m_Renderer2D;
  PicoEngine::RendererDebugSettings m_DebugSettings{.ShowColliders = true, .ShowCollisionContacts = true, .ShowContactNormals = true};

  PicoEngine::Scene m_Scene;
  PicoEngine::OrthographicCameraController m_CameraController;

  PicoEngine::Entity m_Mario;

  // Enemies
  PicoEngine::Entity m_PiranhaPlant;
  PicoEngine::Entity m_Goomba;
  PicoEngine::Entity m_Koopa;

  // Sprite sheets
  // TODO: do they have to be shared_ptr? or can they be unique_ptr? or not pointers at all?
  // better to be on the stack since they are sheets
  std::shared_ptr<Texture> m_WorldSpriteSheet;
  std::shared_ptr<Texture> m_ItemsSpriteSheet;
  std::shared_ptr<Texture> m_MarioBrosSpriteSheet;
  std::shared_ptr<Texture> m_CharactersSpriteSheet;

  // Mario animation
  std::array<std::shared_ptr<PicoEngine::SubTexture2D>, 11> m_MarioSmallFrames;
  std::array<std::shared_ptr<PicoEngine::SubTexture2D>, 11> m_MarioBigFrames;
  std::array<std::shared_ptr<PicoEngine::SubTexture2D>, 11> m_MarioFireFrames;
  std::array<std::shared_ptr<PicoEngine::SubTexture2D>, 11> m_MarioBigFireFrames; // TODO: handle this
  std::array<std::shared_ptr<PicoEngine::SubTexture2D>, 11> m_MarioDeathFrames;

  std::shared_ptr<PicoEngine::AnimationClip> m_IdleAnimationClip;
  std::shared_ptr<PicoEngine::AnimationClip> m_WalkingAnimationClip;
  std::shared_ptr<PicoEngine::AnimationClip> m_JumpingAnimationClip;
  std::shared_ptr<PicoEngine::AnimationClip> m_DeathAnimationClip;

  // Enemies animation
  std::array<std::shared_ptr<PicoEngine::SubTexture2D>, 11> m_PiranhaPlantFrames;
  std::array<std::shared_ptr<PicoEngine::SubTexture2D>, 11> m_GoombaFrames;
  std::array<std::shared_ptr<PicoEngine::SubTexture2D>, 11> m_KoopaFrames;

  std::shared_ptr<PicoEngine::AnimationClip> m_PiranhaPlantAnimationClip;
  std::shared_ptr<PicoEngine::AnimationClip> m_GoombaWalkingAnimationClip;
  std::shared_ptr<PicoEngine::AnimationClip> m_GoombaSquashedAnimationClip;
  std::shared_ptr<PicoEngine::AnimationClip> m_KoopaWalkingAnimationClip;
  std::shared_ptr<PicoEngine::AnimationClip> m_KoopaSquashedAnimationClip;

  // Map
  TileSet m_TileSet;
  TileMap m_TileMap;
};
