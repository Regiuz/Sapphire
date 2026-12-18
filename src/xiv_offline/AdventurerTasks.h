#pragma once

#include "OfflineRules.h"
#include <Common.h>
#include <ForwardsZone.h>
#include <set>
#include <vector>

namespace Sapphire::World::AdventurerTasks
{
  enum class Activity
  {
    Travel,
    Duty,
    Visit,
    Inspect,
    Shop,
    Accept,
    Hunt,
    Report
  };

  struct Objective {
    Activity activity;
    Common::Vector3 position;
    uint32_t enemy = 0;
    uint8_t count = 1;
  };

  struct Assignment {
    uint32_t questId = 0;
    uint16_t level = 0;
    std::vector< Objective > steps;
  };

  struct Area {
    std::vector< Objective > stops;
    std::vector< Assignment > duties;
    std::vector< Assignment > quests;

    bool canAccept( uint32_t questId, const Entity::Player& player, const std::set< uint32_t >& completed ) const;
  };

  Area load( uint16_t territoryType, const VisitorRules& rules );
}// namespace Sapphire::World::AdventurerTasks
