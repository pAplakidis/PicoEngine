#pragma once

#include <functional>

#include "AABB.h"

namespace PicoEngine
{
  class IStaticCollisionProvider2D
  {
  public:
    virtual ~IStaticCollisionProvider2D() = default;
    virtual void QueryAABBs(const AABB &region, const std::function<void(const AABB &)> &callback) const = 0;
  };
}
