#pragma once

#include <Common.h>
#include <vector>

namespace Excel
{
  struct QuestRewardStruct;
}

namespace Sapphire::World::QuestRewards
{
  std::vector< Common::UnlockEntry > getUnlocks( const Excel::QuestRewardStruct& reward );
}// namespace Sapphire::World::QuestRewards
