#include "TileMap.h"

#include <algorithm>
#include <cmath>
#include <sstream>

#include "glm/gtc/matrix_transform.hpp"

#include "Core/src/Util/Log.h"

TileType CharToTileType(char c)
{
  switch (c)
  {
  case '.':
    return TileType::Empty;

  // Ground
  case 'T':
    return TileType::GroundTop;
  case 'G':
    return TileType::GroundFill;
  case '[':
    return TileType::GroundLeft;
  case ']':
    return TileType::GroundRight;

  // Blocks
  case 'B':
    return TileType::Brick;
  case '?':
    return TileType::QuestionBlock;
  case 'U':
    return TileType::UsedBlock;
  case 'S':
    return TileType::SolidBlock;
  case 'H':
    return TileType::HiddenBlock;

  // Pipes
  case 'L':
    return TileType::PipeTopLeft;
  case 'R':
    return TileType::PipeTopRight;
  case 'l':
    return TileType::PipeBodyLeft;
  case 'r':
    return TileType::PipeBodyRight;

  // Stairs / platforms
  case '#':
    return TileType::StairBlock;
  case '=':
    return TileType::Platform;

  // Flag / castle
  case '|':
    return TileType::FlagPole;
  case 'F':
    return TileType::FlagTop;
  case 'C':
    return TileType::CastleBlock;

  // Decoration
  case 'c':
    return TileType::Cloud;
  case 'b':
    return TileType::Bush;
  case 'h':
    return TileType::Hill;

  default:
    return TileType::Empty;
  }
}

// TODO: move to Utils
std::string LoadTextFile(const std::string &filepath)
{
  std::ifstream file(filepath);

  std::stringstream buffer;
  buffer << file.rdbuf();

  return buffer.str();
}

TileMap::TileMap(const std::string &map)
{
  std::string line;
  std::istringstream stream(map);

  while (std::getline(stream, line))
  {
    if (m_Width == 0)
      m_Width = line.length();

    if (line.size() != m_Width)
    {
      LOG_CORE_ERROR("TileMap row has incorrect width");
      return;
    }

    for (char c : line)
    {
      m_Tiles.push_back(CharToTileType(c));
    }

    ++m_Height;
  }
}

PicoEngine::AABB TileMap::GetTileAABB(unsigned int x, unsigned int y) const
{
  const glm::vec2 center{static_cast<float>(x), static_cast<float>(m_Height - 1 - y)};

  constexpr glm::vec2 halfSize{0.5f, 0.5f};

  return {center - halfSize, center + halfSize};
}

void TileMap::QueryAABBs(const PicoEngine::AABB &region, const std::function<void(const PicoEngine::AABB &)> &callback) const
{
  if (!m_TileSet || m_Width == 0 || m_Height == 0)
    return;

  // Convert the world-space region into candidate tile indices.
  // Include a small amount of extra coverage at cell boundaries.
  const int minCol = static_cast<int>(std::floor(region.min.x - 0.5f));
  const int maxCol = static_cast<int>(std::ceil(region.max.x + 0.5f));

  // TileMap rows are top-to-bottom, while world Y increases upward.
  const float topRowWorldY = static_cast<float>(m_Height - 1);

  const int minRow = static_cast<int>(std::floor(topRowWorldY - region.max.y - 0.5f));
  const int maxRow = static_cast<int>(std::ceil(topRowWorldY - region.min.y + 0.5f));

  // Clamp the candidate range to valid map coordinates.
  const int startX = std::max(0, minCol);
  const int endX = std::min(static_cast<int>(m_Width) - 1, maxCol);

  const int startY = std::max(0, minRow);
  const int endY = std::min(static_cast<int>(m_Height) - 1, maxRow);

  if (startX > endX || startY > endY)
    return;

  for (int y = startY; y <= endY; ++y)
  {
    for (int x = startX; x <= endX; ++x)
    {
      const TileType tile = GetTile(static_cast<unsigned int>(x), static_cast<unsigned int>(y));

      if (tile == TileType::Empty)
        continue;

      const TileCollisionType collision = m_TileSet->GetCollisionType(tile);

      // OneWay and None are intentionally ignored for now.
      if (collision != TileCollisionType::Solid)
        continue;

      const PicoEngine::AABB tileBounds = GetTileAABB(static_cast<unsigned int>(x), static_cast<unsigned int>(y));

      // Only emit AABBs that intersect the query region.
      if (!tileBounds.Intersects(region))
        continue;

      callback(tileBounds);
    }
  }
}

void TileMap::Render(PicoEngine::Renderer2D &renderer, const TileSet &tileSet) const
{
  for (unsigned int y = 0; y < m_Height; y++)
  {
    for (unsigned int x = 0; x < m_Width; x++)
    {
      TileType tileType = GetTile(x, y);

      if (tileType == TileType::Empty)
        continue;

      auto tileTexture = tileSet.GetTile(tileType);
      glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(static_cast<float>(x), static_cast<float>(m_Height - 1 - y), 0.0f));
      renderer.DrawQuad(transform, *tileTexture);
    }
  }
}

void TileMap::RenderCollisionDebug(PicoEngine::Renderer2D &renderer) const
{
  if (!m_TileSet)
    return;

  for (unsigned int y = 0; y < m_Height; ++y)
  {
    for (unsigned int x = 0; x < m_Width; ++x)
    {
      const TileType tile = GetTile(x, y);

      if (tile == TileType::Empty)
        continue;

      if (m_TileSet->GetCollisionType(tile) !=
          TileCollisionType::Solid)
        continue;

      const PicoEngine::AABB tileBounds = GetTileAABB(x, y);

      renderer.DrawAABB(tileBounds, Vec4{0.2f, 0.8f, 1.0f, 1.0f});
    }
  }
}
