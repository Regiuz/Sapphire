#pragma once

#include <ForwardsZone.h>
#include <string>
#include <functional>

namespace Sapphire::World::BattleLeve
{
  // The offline player has one active leve. Keep its director handle
  // independent of the Leve sheet row carried in DirectorInit.
  constexpr uint32_t DirectorId = 0x80010002;
  void finishReturn( Entity::Player& player );
  bool onTalk( Entity::Player& player, uint64_t target );
  bool onEmote( Entity::Player& player, uint64_t target, uint32_t emote );
  // LeveDirector.OnNotice and OnScene00002 share these wire values.
  enum Result : uint32_t { Success = 1, Retired = 2, FailedTimer = 3 };

  void sendJournal( Entity::Player& player );
  bool syncDirector( Entity::Player& player );
  using ContinueQuest = std::function< void( Entity::Player& ) >;
  void offerBentbranch( Entity::Player& player, ContinueQuest next );
  void redeemBentbranch( Entity::Player& player, ContinueQuest next );
  void onQuestChanged( Entity::Player& player, uint16_t questId, bool finished );
  void handleJournal( Entity::Player& player, uint32_t command, uint32_t id, uint32_t difficulty );
  bool showTrialGuide( Entity::Player& player );
  bool openAssignment( Entity::Player& player, uint64_t actorId, uint32_t eventId );
  bool handleCommand( Entity::Player& player, const std::string& message );
  void update( Entity::Player& player, uint64_t tick );
  void credit( Entity::Player& player, Entity::BNpc& enemy );
  void leave( Entity::Player& player );
}
