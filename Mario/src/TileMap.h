#pragma once

#include <vector>

#include "TileSet.h"
#include "Core/src/Renderer/Renderer2D.h"
#include "Core/src/Physics/IStaticCollisionProvider2D.h"

using TileID = TileType;

class TileMap : public PicoEngine::IStaticCollisionProvider2D
{
public:
  // TODO: load from file
  TileMap(const std::string &map);

  TileType GetTile(unsigned int x, unsigned int y) const
  {
    if (x >= m_Width || y >= m_Height)
      return TileType::Empty;

    return m_Tiles[y * m_Width + x];
  }

  void Render(PicoEngine::Renderer2D &renderer, const TileSet &tileSet) const;
  void RenderCollisionDebug(PicoEngine::Renderer2D &renderer) const;

  PicoEngine::AABB GetTileAABB(unsigned int x, unsigned int y) const;

  void SetTileSet(const TileSet &tileSet)
  {
    m_TileSet = &tileSet;
    RebuildCollisionGeometry();
  }

  void RebuildCollisionGeometry();
  void QueryAABBs(const PicoEngine::AABB &region, const std::function<void(const PicoEngine::AABB &)> &callback) const override;

private:
  unsigned int m_Width = 0;
  unsigned int m_Height = 0;
  std::vector<TileID> m_Tiles;
  const TileSet *m_TileSet = nullptr; // Non-owning
  std::vector<PicoEngine::AABB> m_CollisionRects;
};
