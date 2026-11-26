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

void TileMap::RebuildCollisionGeometry()
{
  m_CollisionRects.clear();

  if (!m_TileSet || m_Width == 0 || m_Height == 0)
    return;

  // Tracks cells that have already been assigned to a collider.
  std::vector<bool> visited(m_Width * m_Height, false);

  const auto index = [this](unsigned int x, unsigned int y)
  {
    return y * m_Width + x;
  };

  const auto isAvailableSolid = [&](unsigned int x, unsigned int y)
  {
    if (x >= m_Width || y >= m_Height)
      return false;

    if (visited[index(x, y)])
      return false;

    const TileType tile = GetTile(x, y);

    return tile != TileType::Empty && m_TileSet->GetCollisionType(tile) == TileCollisionType::Solid;
  };

  for (unsigned int y = 0; y < m_Height; ++y)
  {
    for (unsigned int x = 0; x < m_Width; ++x)
    {
      if (!isAvailableSolid(x, y))
        continue;

      // 1. Extend horizontally.
      unsigned int width = 1;

      while (width < m_Width - x && isAvailableSolid(x + width, y))
      {
        ++width;
      }

      // 2. Extend vertically while the entire row is solid.
      unsigned int height = 1;

      while (height < m_Height - y)
      {
        bool rowIsSolid = true;

        for (unsigned int dx = 0; dx < width; ++dx)
        {
          if (!isAvailableSolid(x + dx, y + height))
          {
            rowIsSolid = false;
            break;
          }
        }

        if (!rowIsSolid)
          break;

        ++height;
      }

      // 3. Mark all merged cells as visited.
      for (unsigned int dy = 0; dy < height; ++dy)
      {
        for (unsigned int dx = 0; dx < width; ++dx)
        {
          visited[index(x + dx, y + dy)] = true;
        }
      }

      // 4. Convert tile coordinates into world-space bounds.
      // Remember: TileMap Y increases downward,
      // while world Y increases upward.

      const PicoEngine::AABB topLeft = GetTileAABB(x, y);
      const PicoEngine::AABB bottomRight = GetTileAABB(x + width - 1, y + height - 1);
      const PicoEngine::AABB merged{{topLeft.min.x, bottomRight.min.y}, {bottomRight.max.x, topLeft.max.y}};
      m_CollisionRects.push_back(merged);
    }
  }
}

void TileMap::QueryAABBs(const PicoEngine::AABB &region, const std::function<void(const PicoEngine::AABB &)> &callback) const
{
  for (const auto &bounds : m_CollisionRects)
  {
    if (!bounds.Intersects(region))
      continue;

    callback(bounds);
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
  for (const auto &bounds : m_CollisionRects)
  {
    renderer.DrawAABB(bounds, Vec4{0.2f, 0.8f, 1.0f, 1.0f});
  }
}
