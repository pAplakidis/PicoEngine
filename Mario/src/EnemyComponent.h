#pragma once

enum class EnemyType
{
  Generic,
  PiranhaPlant,
  Goomba,
  KoopaTroopa,
  HammerBro,
  Bowser
};

struct EnemyComponent
{
  EnemyType Type = EnemyType::Generic;
  bool IsDefeated = false;
};
