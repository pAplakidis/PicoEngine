#pragma once

#include <memory>
#include <unordered_map>

#include "Core/src/Renderer/GL/SubTexture2D.h"

// TODO: move to engine

enum class TileCollisionType
{
  None,
  Solid,
  OneWay
};

struct TileDefinition
{
  std::shared_ptr<PicoEngine::SubTexture2D> texture;
  TileCollisionType collisionType = TileCollisionType::None;
};

enum class TileType
{
  Empty,

  // Ground
  GroundTop,   // solid collider
  GroundFill,  // sollid collider
  GroundLeft,  // solid collider
  GroundRight, // solid collider

  // Blocks
  Brick,         // solid collider
  QuestionBlock, // solid collider
  UsedBlock,     // solid collider
  SolidBlock,    // solid collider
  HiddenBlock,   // solid collider

  // Pipes
  PipeTopLeft,
  PipeTopRight,
  PipeBodyLeft,
  PipeBodyRight,

  // Stairs / platforms
  StairBlock, // solid collider
  Platform,   // OneWay collider

  // Decorations / level structures
  FlagPole,
  FlagTop,
  CastleBlock,

  // Optional environment
  Cloud,
  Bush,
  Hill
};

class TileSet
{
public:
  TileSet() = default;

  void AddTile(TileType type, std::shared_ptr<PicoEngine::SubTexture2D> texture, TileCollisionType collision = TileCollisionType::None)
  {
    m_Tiles[type] = {std::move(texture), collision};
  }

  const TileDefinition &GetDefinition(TileType type) const
  {
    return m_Tiles.at(type);
  }

  std::shared_ptr<PicoEngine::SubTexture2D> GetTile(TileType type) const
  {
    return GetDefinition(type).texture;
  }

  TileCollisionType GetCollisionType(TileType type) const
  {
    if (type == TileType::Empty)
      return TileCollisionType::None;

    return GetDefinition(type).collisionType;
  }

private:
  std::unordered_map<TileType, TileDefinition> m_Tiles;
};
