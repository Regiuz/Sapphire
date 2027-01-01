#pragma once

#include <ForwardsZone.h>
#include <Actor/BNpc.h>

namespace Sapphire::World::Regicide
{
  inline constexpr uint32_t Layout = 4515258;
  inline constexpr uint32_t QuestId = 66726;
  inline constexpr uint16_t TrackQuestId = static_cast< uint16_t >( QuestId );

  inline bool isGuard( const Entity::BNpc& npc )
  {
    return npc.getLayoutId() == Layout && npc.getDirectorId() == QuestId;
  }

  Entity::BNpcPtr start( Entity::Player& player, Sapphire::Territory& zone );
  void leave( Entity::Player& player );
}
