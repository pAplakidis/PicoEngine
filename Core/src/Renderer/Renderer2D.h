#pragma once

#include <array>
#include <vector>
#include <memory>
#include <stdint.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

#include "RendererAPI.h"
#include "GL/BatchVertex.h"
#include "GL/VertexArray.h"
#include "GL/VertexBuffer.h"
#include "GL/IndexBuffer.h"
#include "GL/Shader.h"
#include "GL/Texture.h"
#include "GL/SubTexture2D.h"
#include "Camera/OrthographicCamera.h"
#include "Physics/AABB.h"

namespace PicoEngine
{

  class Renderer2D
  {
  public:
    Renderer2D();

    void Init();
    void Shutdown();

    void BeginScene(PicoEngine::OrthographicCamera &camera);
    void EndScene();

    void DrawTriangle(const glm::vec2 &position, float size, const Vec4 &color);

    void DrawQuad(const glm::vec2 &position, const glm::vec2 &size, const Vec4 &color);
    void DrawQuad(const glm::vec2 &position, float rotation, const glm::vec2 &size, const Vec4 &color);
    void DrawQuad(const glm::mat4 &transform, const Vec4 &color);

    void DrawQuad(const glm::vec2 &position, const glm::vec2 &size, const SubTexture2D &subTexture);
    void DrawQuad(const glm::vec2 &position, float rotation, const glm::vec2 &size, const SubTexture2D &subTexture);
    void DrawQuad(const glm::mat4 &transform, const SubTexture2D &subTexture, bool flipX = false, bool flipY = false); // TODO: might need to do this to Texture version as well

    void DrawQuad(const glm::vec2 &position, const glm::vec2 &size, const Texture &texture);
    void DrawQuad(const glm::vec2 &position, float rotation, const glm::vec2 &size, const Texture &texture);
    void DrawQuad(const glm::mat4 &transform, const Texture &texture);

    void DrawAABB(const AABB &aabb, const Vec4 &color);

    static constexpr uint32_t GetMaxQuads() { return MaxQuads; }

    bool IsWireframeEnabled() { return s_WireframeEnabled; }
    void SetWireframeEnabled(bool enabled) { s_WireframeEnabled = enabled; }

    struct Statistics
    {
      uint32_t DrawCalls = 0;
      uint32_t QuadCount = 0;
      uint32_t TriangleCount = 0;

      uint32_t GetTotalVertexCount() const { return QuadCount * 4 + TriangleCount * 3; }
      uint32_t GetTotalIndexCount() const { return QuadCount * 6 + TriangleCount * 3; }
    };

    static Statistics GetStats();
    static void ResetStats();

  private:
    void Flush();
    float GetTextureIndex(const Texture &texture);

  private:
    static constexpr size_t MaxQuads = 10000;
    static constexpr const size_t MaxVertices = 4 * MaxQuads;
    static constexpr const size_t MaxIndices = 6 * MaxQuads;
    static constexpr const size_t MaxTextureSlots = 32; // TODO: query this from GPU(?)

    std::vector<Vertex> m_Vertices;
    std::vector<unsigned int> m_Indices;

    std::array<const Texture *, MaxTextureSlots> m_TextureSlots{};
    uint32_t m_TextureSlotIndex = 1; // 0 = white texture, 1+ = actual textures
    std::unique_ptr<Texture> m_WhiteTexture;

    std::unique_ptr<VertexArray> m_VAO;
    std::unique_ptr<VertexBuffer> m_VertexBuffer;
    std::unique_ptr<IndexBuffer> m_IndexBuffer;
    std::unique_ptr<Shader> m_Shader;

    glm::mat4 m_ViewProjection{1.0f};
    glm::mat4 m_Transform{1.0f};

    static bool s_WireframeEnabled;
    static Statistics s_Stats;
  };
}
