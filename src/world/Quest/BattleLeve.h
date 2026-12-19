#pragma once

#include <ForwardsZone.h>
#include <string>

namespace Sapphire::World::BattleLeve
{
  void sendJournal( Entity::Player& player );
  void onQuestChanged( Entity::Player& player, uint16_t questId, bool finished );
  void handleJournal( Entity::Player& player, uint32_t command, uint32_t id, uint32_t difficulty );
  bool showTrialGuide( Entity::Player& player );
  bool openAssignment( Entity::Player& player, uint64_t actorId, uint32_t eventId );
  bool handleCommand( Entity::Player& player, const std::string& message );
  void update( Entity::Player& player, uint64_t tick );
  void credit( Entity::Player& player, Entity::BNpc& enemy );
  void leave( Entity::Player& player );
}
