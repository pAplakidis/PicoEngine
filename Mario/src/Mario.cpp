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
  GameLayer()
      : Layer("GameLayer"),
        m_Renderer2D(PicoEngine::Renderer::GetRenderer2D()),
        m_CameraController(
            static_cast<float>(PicoEngine::Application::Get().GetWindow().GetWidth()) /
            static_cast<float>(PicoEngine::Application::Get().GetWindow().GetHeight())),
        m_TileMap(Level1Map)
  {
    // Load sprite sheets
    m_WorldSpriteSheet = std::make_shared<Texture>(MARIO_RESOURCES_PATH "textures/world_tileset.png");
    m_ItemsSpriteSheet = std::make_shared<Texture>(MARIO_RESOURCES_PATH "textures/items-objects.png");
    m_MarioBrosSpriteSheet = std::make_shared<Texture>(MARIO_RESOURCES_PATH "textures/mario_bros.png");
    m_CharactersSpriteSheet = std::make_shared<Texture>(MARIO_RESOURCES_PATH "textures/characters.png");

    // setup mario subtextures
    struct SpriteRect
    {
      float x, y, width, height;
    };

    // TODO: move to a json file or something, and load it at runtime
    // Small Mario
    constexpr std::array<SpriteRect, 11> SmallRects{{{178, 32, 12, 16}, // Standing
                                                     {80, 32, 15, 16},  // Walking 1
                                                     {96, 32, 16, 16},  // Walking 2
                                                     {112, 32, 16, 16}, // Walking 3
                                                     {144, 32, 16, 16}, // Jumping
                                                     {130, 32, 14, 16}, // Turning
                                                     {160, 32, 15, 16},
                                                     {320, 8, 16, 24},
                                                     {241, 33, 16, 16},
                                                     {194, 32, 12, 16},
                                                     {210, 33, 12, 16}}};

    // Big Mario
    constexpr std::array<SpriteRect, 11> BigRects{{{176, 0, 16, 32},
                                                   {81, 0, 16, 32},
                                                   {97, 0, 15, 32},
                                                   {113, 0, 15, 32},
                                                   {144, 0, 16, 32},
                                                   {128, 0, 16, 32},
                                                   {336, 0, 16, 32},
                                                   {160, 10, 16, 22},
                                                   {272, 2, 16, 29},
                                                   {193, 2, 16, 29},
                                                   {209, 2, 16, 29}}};

    // Fire Mario
    constexpr std::array<SpriteRect, 11> FireRects{{{176, 48, 16, 32},
                                                    {81, 48, 16, 32},
                                                    {97, 48, 15, 32},
                                                    {113, 48, 15, 32},
                                                    {144, 48, 16, 32},
                                                    {128, 48, 16, 32},
                                                    {336, 48, 16, 32},
                                                    {160, 58, 16, 22},
                                                    {272, 50, 16, 29},
                                                    {193, 50, 16, 29},
                                                    {209, 50, 16, 29}}};

    // Mario death
    constexpr std::array<SpriteRect, 1> DeathRects{{{160, 32, 12, 16}}};

    // Piranha Plant
    constexpr std::array<SpriteRect, 2> PiranhaPlantRects{{{125, 180, 16, 23},
                                                           {144, 180, 16, 23}}};

    // Goomba
    constexpr std::array<SpriteRect, 2> GoombaRects{{{296, 187, 16, 16},
                                                     {315, 187, 16, 16}}};
    constexpr std::array<SpriteRect, 1> GoombaSquashedRects{{{277, 187, 16, 16}}};

    // Koopa Troopa (right-facing)
    constexpr std::array<SpriteRect, 2> KoopaTroopaRects{{{296, 206, 16, 24},
                                                          {315, 206, 16, 24}}};
    // Koopa Troopa Shell
    constexpr std::array<SpriteRect, 1> KoopaTroopaSquashedRects{{{353, 206, 16, 24}}};

    // Helper to create a subtexture from a pixel rectangle.
    const auto makeFrame = [](const SpriteRect &r, const std::shared_ptr<Texture> &texture)
    {
      return PicoEngine::SubTexture2D::CreateFromPixels(texture, {r.x, r.y}, {r.x + r.width, r.y + r.height});
    };

    // Load all Mario frames.
    for (size_t i = 0; i < SmallRects.size(); ++i)
    {
      m_MarioSmallFrames[i] = makeFrame(SmallRects[i], m_MarioBrosSpriteSheet);
      m_MarioBigFrames[i] = makeFrame(BigRects[i], m_MarioBrosSpriteSheet);
      m_MarioFireFrames[i] = makeFrame(FireRects[i], m_MarioBrosSpriteSheet);
    }
    m_MarioDeathFrames[0] = makeFrame(DeathRects[0], m_MarioBrosSpriteSheet);

    // TODO: add AnimationController that holds the map of named clips
    // Make animation clips for Mario
    m_IdleAnimationClip = std::make_shared<PicoEngine::AnimationClip>("Idle", true);
    m_IdleAnimationClip->AddFrame(m_MarioSmallFrames[0], 0.12f);

    m_WalkingAnimationClip = std::make_shared<PicoEngine::AnimationClip>("Walking", true);
    m_WalkingAnimationClip->AddFrame(m_MarioSmallFrames[1], 0.12f);
    m_WalkingAnimationClip->AddFrame(m_MarioSmallFrames[2], 0.12f);
    m_WalkingAnimationClip->AddFrame(m_MarioSmallFrames[3], 0.12f);

    m_JumpingAnimationClip = std::make_shared<PicoEngine::AnimationClip>("Jumping", false);
    m_JumpingAnimationClip->AddFrame(m_MarioSmallFrames[4], 0.12f);

    m_DeathAnimationClip = std::make_shared<PicoEngine::AnimationClip>("Death", false);
    m_DeathAnimationClip->AddFrame(m_MarioDeathFrames[0], 0.12f);

    // Load piranha plant frames
    for (size_t i = 0; i < PiranhaPlantRects.size(); ++i)
    {
      m_PiranhaPlantFrames[i] = makeFrame(PiranhaPlantRects[i], m_CharactersSpriteSheet);
    }

    // Make animation clips for Piranha Plant
    m_PiranhaPlantAnimationClip = std::make_shared<PicoEngine::AnimationClip>("PiranhaPlant", true);
    m_PiranhaPlantAnimationClip->AddFrame(m_PiranhaPlantFrames[0], 0.24f);
    m_PiranhaPlantAnimationClip->AddFrame(m_PiranhaPlantFrames[1], 0.24f);

    // Load goomba frames
    for (size_t i = 0; i < GoombaRects.size(); ++i)
    {
      m_GoombaFrames[i] = makeFrame(GoombaRects[i], m_CharactersSpriteSheet);
    }

    // Make animation clips for Goomba
    m_GoombaWalkingAnimationClip = std::make_shared<PicoEngine::AnimationClip>("GoombaWalking", true);
    m_GoombaWalkingAnimationClip->AddFrame(m_GoombaFrames[0], 0.12f);
    m_GoombaWalkingAnimationClip->AddFrame(m_GoombaFrames[1], 0.12f);

    m_GoombaSquashedAnimationClip = std::make_shared<PicoEngine::AnimationClip>("Squashed", false);
    m_GoombaSquashedAnimationClip->AddFrame(makeFrame(GoombaSquashedRects[0], m_CharactersSpriteSheet), 0.5f);

    // Load Koopa Troopa frames
    for (size_t i = 0; i < KoopaTroopaRects.size(); ++i)
    {
      m_KoopaFrames[i] = makeFrame(KoopaTroopaRects[i], m_CharactersSpriteSheet);
    }

    // Make animation clips for Koopa Troopa
    m_KoopaWalkingAnimationClip = std::make_shared<PicoEngine::AnimationClip>("KoopaWalking", true);
    m_KoopaWalkingAnimationClip->AddFrame(m_KoopaFrames[0], 0.12f);
    m_KoopaWalkingAnimationClip->AddFrame(m_KoopaFrames[1], 0.12f);

    m_KoopaSquashedAnimationClip = std::make_shared<PicoEngine::AnimationClip>("Squashed", false);
    m_KoopaSquashedAnimationClip->AddFrame(makeFrame(KoopaTroopaSquashedRects[0], m_CharactersSpriteSheet), 0.5f);

    // Camera setup
    m_CameraController.SetZoomLevel(10.0f);
    m_CameraController.SetPanningEnabled(false);
    m_CameraController.SetZoomingEnabled(false);

    // init world tiles
    constexpr glm::vec2 TileSize{16.0f, 16.0f};

    m_TileSet.AddTile(TileType::GroundTop, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {0, 0}, TileSize), TileCollisionType::Solid);
    m_TileSet.AddTile(TileType::GroundFill, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {0, 1}, TileSize), TileCollisionType::Solid);
    m_TileSet.AddTile(TileType::GroundLeft, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {1, 0}, TileSize), TileCollisionType::Solid);
    m_TileSet.AddTile(TileType::GroundRight, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {1, 1}, TileSize), TileCollisionType::Solid);

    m_TileSet.AddTile(TileType::Brick, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {1, 0}, TileSize), TileCollisionType::Solid);
    m_TileSet.AddTile(TileType::QuestionBlock, PicoEngine::SubTexture2D::CreateFromCoords(m_ItemsSpriteSheet, {0, 4}, TileSize), TileCollisionType::Solid);
    m_TileSet.AddTile(TileType::UsedBlock, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {2, 2}, TileSize), TileCollisionType::Solid);
    m_TileSet.AddTile(TileType::SolidBlock, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {2, 0}, TileSize), TileCollisionType::Solid);
    m_TileSet.AddTile(TileType::HiddenBlock, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {4, 3}, TileSize), TileCollisionType::None);

    m_TileSet.AddTile(TileType::PipeTopLeft, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {0, 3}, TileSize), TileCollisionType::Solid);
    m_TileSet.AddTile(TileType::PipeTopRight, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {1, 3}, TileSize), TileCollisionType::Solid);
    m_TileSet.AddTile(TileType::PipeBodyLeft, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {0, 4}, TileSize), TileCollisionType::Solid);
    m_TileSet.AddTile(TileType::PipeBodyRight, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {1, 4}, TileSize), TileCollisionType::Solid);

    m_TileSet.AddTile(TileType::StairBlock, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {3, 3}, TileSize), TileCollisionType::Solid);
    m_TileSet.AddTile(TileType::Platform, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {10, 3}, TileSize), TileCollisionType::OneWay);

    m_TileSet.AddTile(TileType::FlagPole, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {10, 3}, TileSize), TileCollisionType::None);
    m_TileSet.AddTile(TileType::FlagTop, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {9, 3}, TileSize), TileCollisionType::None);
    m_TileSet.AddTile(TileType::CastleBlock, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {3, 6}, TileSize), TileCollisionType::Solid);

    m_TileSet.AddTile(TileType::Cloud, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {2, 7}, TileSize), TileCollisionType::None);
    m_TileSet.AddTile(TileType::Bush, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {1, 6}, TileSize), TileCollisionType::None);
    m_TileSet.AddTile(TileType::Hill, PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {3, 5}, TileSize), TileCollisionType::None);

    m_TileMap.SetTileSet(m_TileSet);
    m_Scene.SetStaticCollisionProvider(&m_TileMap);
  }

  void OnAttach() override
  {
    // Render player
    m_Mario = m_Scene.CreateEntity("Mario");
    m_Mario.AddComponent<PicoEngine::SpriteRendererComponent>(m_MarioSmallFrames[0]);

    auto &transform = m_Mario.GetComponent<PicoEngine::TransformComponent>();
    // transform.SetPosition({0.0f, 2.0f, 0.0f});
    transform.SetPosition({5.0f, 2.0f, 0.0f});

    m_Mario.AddComponent<PicoEngine::BoxCollider2DComponent>(glm::vec2{1.0f, 1.0f}, false);
    m_Mario.AddComponent<PicoEngine::RigidBody2DComponent>(PicoEngine::BodyType::Dynamic);

    auto &animator = m_Mario.AddComponent<PicoEngine::AnimatorComponent>();
    animator.AddAnimation("Idle", m_IdleAnimationClip);
    animator.AddAnimation("Walking", m_WalkingAnimationClip);
    animator.AddAnimation("Jumping", m_JumpingAnimationClip);
    animator.AddAnimation("Death", m_DeathAnimationClip);
    animator.Play("Idle");

    auto marioScript = std::make_shared<MarioScript>();
    m_Mario.AddComponent<PicoEngine::ScriptComponent>(
        [marioScript](PicoEngine::Entity entity)
        {
          marioScript->Setup(entity);
        },
        [marioScript](PicoEngine::Entity entity, float deltaTime)
        {
          marioScript->Loop(entity, deltaTime);
        });

    // TODO:
    // give ScriptComponent a templated helper : auto &script = mario.AddComponent<ScriptComponent>();
    // script.Bind<MarioScript>();
    // Then MarioScript could simply be : class MarioScript
    // {
    // public:
    //   void Setup(PicoEngine::Entity entity)
    //   {
    //   }

    //   void Loop(PicoEngine::Entity entity, float dt)
    //   {
    //   }
    // };

    auto block = m_Scene.CreateEntity("CollisionTestBlock");
    auto &blockTransform = block.GetComponent<PicoEngine::TransformComponent>();
    blockTransform.SetPosition({3.0f, 2.0f, 0.0f});
    block.AddComponent<PicoEngine::BoxCollider2DComponent>();
    block.AddComponent<PicoEngine::SpriteRendererComponent>(PicoEngine::SubTexture2D::CreateFromCoords(m_WorldSpriteSheet, {1, 0}, {16.0f, 16.0f}));

    // Create enemies
    // Piranha plant
    m_PiranhaPlant = m_Scene.CreateEntity("PiranhaPlant");
    m_PiranhaPlant.AddComponent<EnemyComponent>(EnemyType::PiranhaPlant);

    auto &piranhaTransform = m_PiranhaPlant.GetComponent<PicoEngine::TransformComponent>();
    piranhaTransform.SetPosition({29.0f, 4.0f, 0.0f});

    m_PiranhaPlant.AddComponent<PicoEngine::BoxCollider2DComponent>(glm::vec2{1.0f, 1.0f}, false);
    m_PiranhaPlant.AddComponent<PicoEngine::RigidBody2DComponent>(PicoEngine::BodyType::Dynamic);

    m_PiranhaPlant.AddComponent<PicoEngine::SpriteRendererComponent>(m_PiranhaPlantFrames[0]);

    auto &piranhaAnimator = m_PiranhaPlant.AddComponent<PicoEngine::AnimatorComponent>();
    piranhaAnimator.AddAnimation("PiranhaPlant", m_PiranhaPlantAnimationClip);
    piranhaAnimator.Play("PiranhaPlant");

    // Goomba
    m_Goomba = m_Scene.CreateEntity("Goomba");

    m_Goomba.AddComponent<EnemyComponent>(EnemyType::Goomba);

    auto &goombaTransform = m_Goomba.GetComponent<PicoEngine::TransformComponent>();
    goombaTransform.SetPosition({12.0f, 3.0f, 0.0f});

    m_Goomba.AddComponent<PicoEngine::BoxCollider2DComponent>(glm::vec2{1.0f, 1.0f}, false);
    m_Goomba.AddComponent<PicoEngine::RigidBody2DComponent>(PicoEngine::BodyType::Dynamic);

    m_Goomba.AddComponent<PicoEngine::SpriteRendererComponent>(m_GoombaFrames[0]);

    auto &goombaAnimator = m_Goomba.AddComponent<PicoEngine::AnimatorComponent>();
    goombaAnimator.AddAnimation("Walking", m_GoombaWalkingAnimationClip);
    goombaAnimator.AddAnimation("Squashed", m_GoombaSquashedAnimationClip);
    goombaAnimator.Play("Walking");

    auto goombaScript = std::make_shared<GoombaScript>();
    m_Goomba.AddComponent<PicoEngine::ScriptComponent>(
        [goombaScript](PicoEngine::Entity entity)
        {
          goombaScript->Setup(entity);
        },
        [goombaScript](PicoEngine::Entity entity, float deltaTime)
        {
          goombaScript->Loop(entity, deltaTime);
        });

    // Koopa Troopa
    m_Koopa = m_Scene.CreateEntity("KoopaTroopa");

    m_Koopa.AddComponent<EnemyComponent>(EnemyType::KoopaTroopa);

    auto &koopaTransform = m_Koopa.GetComponent<PicoEngine::TransformComponent>();
    koopaTransform.SetPosition({35.0f, 3.0f, 0.0f});

    m_Koopa.AddComponent<PicoEngine::BoxCollider2DComponent>(glm::vec2{1.0f, 1.0f}, false);
    m_Koopa.AddComponent<PicoEngine::RigidBody2DComponent>(PicoEngine::BodyType::Dynamic);

    m_Koopa.AddComponent<PicoEngine::SpriteRendererComponent>(m_KoopaFrames[0]);

    auto &koopaAnimator = m_Koopa.AddComponent<PicoEngine::AnimatorComponent>();
    koopaAnimator.AddAnimation("Walking", m_KoopaWalkingAnimationClip);
    koopaAnimator.AddAnimation("Squashed", m_KoopaSquashedAnimationClip);
    koopaAnimator.Play("Walking");

    auto koopaScript = std::make_shared<KoopaScript>();
    m_Koopa.AddComponent<PicoEngine::ScriptComponent>(
        [koopaScript](PicoEngine::Entity entity)
        {
          koopaScript->Setup(entity);
        },
        [koopaScript](PicoEngine::Entity entity, float deltaTime)
        {
          koopaScript->Loop(entity, deltaTime);
        });
  }

  void OnDetach() override
  {
  }

  void OnUpdate(float deltaTime) override
  {
    m_Scene.OnUpdate(deltaTime);

    const auto &contacts = m_Scene.GetCollisionSystem().GetContacts();
    for (const auto &contact : contacts)
    {
      if (contact.Manifold.IsColliding)
      {
        LOG_TRACE("Collision: Normal ({}, {}), Penetration {}", contact.Manifold.Normal.x, contact.Manifold.Normal.y, contact.Manifold.Penetration);
      }
    }

    m_CameraController.OnUpdate(deltaTime);

    if (!m_Mario)
      return;

    // TODO: CameraEntity(TransformComponent, CameraComponent, CameraFollowComponent) => CameraSystem(Find target entity, calculate follow position, smooth, clamp bounds) => OrthographicCamer(ProjMatrix, ViewMatrix)
    // Follow Mario with the camera
    auto &transform = m_Mario.GetComponent<PicoEngine::TransformComponent>();
    const glm::vec3 playerPosition = transform.GetPosition();

    // Follow horizontally, with a fixed vertical camera position
    glm::vec3 targetPosition{playerPosition.x, 0.0f, 0.0f};
    const glm::vec3 currentPosition = m_CameraController.GetCamera().GetPosition();

    // Frame-rate independent camera smoothing
    constexpr float followSpeed = 8.0f;
    const float t = 1.0f - std::exp(-followSpeed * deltaTime);

    const glm::vec3 newPosition = glm::mix(currentPosition, targetPosition, t);
    m_CameraController.setPosition(newPosition);
  }

  void OnRender() override
  {
    // Reset stats
    PicoEngine::Renderer2D::ResetStats();

    PicoEngine::RendererCommand::SetClearColor(0.36f, 0.67f, 1.0f, 1.0f);
    PicoEngine::RendererCommand::Clear();

    m_Renderer2D.BeginScene(m_CameraController.GetCamera());

    m_TileMap.Render(m_Renderer2D, m_TileSet); // TODO: this should be inside Scene
    m_Scene.Render(m_Renderer2D);

    if (m_DebugSettings.ShowColliders)
    {
      m_Scene.RenderCollisionDebug(m_Renderer2D, m_DebugSettings);
      m_TileMap.RenderCollisionDebug(m_Renderer2D);
    }

    m_Renderer2D.EndScene();
  }

  void OnImGuiRender() override
  {
    const auto stats = PicoEngine::Renderer2D::GetStats();

    // Position outside the Mario window by default
    ImGuiViewport *viewport = ImGui::GetMainViewport();

    ImGui::SetNextWindowPos(ImVec2(viewport->Pos.x + viewport->Size.x + 20.0f, viewport->Pos.y + 50.0f), ImGuiCond_FirstUseEver);

    ImGui::SetNextWindowSize(ImVec2(350.0f, 450.0f), ImGuiCond_FirstUseEver);
    ImGui::Begin("PicoEngine Debug");

    if (ImGui::CollapsingHeader("Renderer2D", ImGuiTreeNodeFlags_DefaultOpen))
    {
      ImGui::Text("Draw calls: %u", stats.DrawCalls);
      ImGui::Text("Quad count: %u", stats.QuadCount);
      ImGui::Text("Vertices: %u", stats.GetTotalVertexCount());
      ImGui::Text("Indices: %u", stats.GetTotalIndexCount());

      ImGuiIO &io = ImGui::GetIO();
      ImGui::Text("FPS: %.1f", io.Framerate);
      ImGui::Text("Frame time: %.3f ms", io.Framerate > 0.0f ? 1000.0f / io.Framerate : 0.0f);
    }

    if (ImGui::CollapsingHeader("Physics Debug", ImGuiTreeNodeFlags_DefaultOpen))
    {
      ImGui::Checkbox("Show Colliders", &m_DebugSettings.ShowColliders);
      ImGui::Checkbox("Show Collision Contacts", &m_DebugSettings.ShowCollisionContacts);
      ImGui::Checkbox("Show Contact Normals", &m_DebugSettings.ShowContactNormals);
    }

    ImGui::End();
  }

  void OnEvent(PicoEngine::Event &event) override
  {
    m_CameraController.OnEvent(event);
  }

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

class MarioApplication : public PicoEngine::Application
{
public:
  MarioApplication()
  {
    PushLayer(new GameLayer());
  }
};

int main()
{
  PicoEngine::Log::Init();
  MarioApplication app;
  app.Run();
  return 0;
}
