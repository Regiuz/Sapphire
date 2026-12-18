#pragma once

#include <filesystem>
#include <map>
#include <set>

#include "CompanionCombat.h"
#include "CompanionGear.h"
#include "CompanionNavigation.h"
#include "OfflineRoster.h"
#include "Network/PacketWrappers/MoveActorPacket.h"

namespace Sapphire::World::OfflinePartyDetail
{
  namespace OfflineRoster = Common::OfflineRoster;

  constexpr uint32_t FIRST_COMPANION_ID = 0x1fff0000;

  enum class TravelMode
  {
    Follow,
    WaitInTown,
    StayOutside
  };

  struct Companion {
    Entity::PlayerPtr pActor;
    CompanionGear gear;
    std::string path;
    uint64_t nextAction = 0;
    uint64_t nextSwing = 0;
    std::weak_ptr< Entity::BNpc > pAttackTarget;
    uint64_t attackAt = 0;
    uint64_t nextAttackCheck = 0;
    CompanionCombat::Recasts recasts;
    uint64_t raisePendingUntil = 0;
    std::weak_ptr< Entity::Chara > pCastTarget;
    bool combatCast = false;
    uint64_t nextGuard = 0;
    uint64_t shieldUntil = 0;
    uint32_t shield = 0;
    // The actor carries the effective level. EXP and saves use the earned job level.
    uint8_t earnedLevel = 1;
    bool visible = false;

    void cancelCast();
    void leaveCombat();
    void detach();
    void clearEffects();
  };

  struct Roster {
    std::weak_ptr< Entity::Player > pOwner;
    std::array< Companion, OfflineRoster::suggestions.size() > companions{};
    OfflineRoster::Lineup lineup{};
    std::set< int > unlocked;
    std::unique_ptr< CompanionNavigation > pNavigation;
    std::weak_ptr< Entity::BNpc > pLastKill;
    uint32_t lastDeathTime = 0;
    uint64_t nextUpdate = 0;
    uint64_t nextRosterCheck = 0;
    uint64_t nextUnlockCheck = 0;
    std::filesystem::file_time_type lineupTime{};
    uint64_t party = 0;
    uint32_t territory = 0;
    TravelMode travel = TravelMode::StayOutside;
    Common::Vector3 waitingPoint{};
    bool navigationPending = false;
    bool raiseOffered = false;
    bool loaded = false;
    int lastJob = -1;
    uint8_t ownerLevel = 0;
    uint8_t levelCap = 0;
    bool inDuty = false;
    uint8_t dutySlots = 0;
    uint8_t reservedSlots = 0;
  };

  extern std::map< uint64_t, Roster > rosters;
  extern std::string partyFolder;
  OfflineRoster::Parties readParties( uint64_t characterId );

  std::shared_ptr< Network::Packets::WorldPackets::Server::MoveActorPacket >
  moveCompanion( Entity::Player& member, const Common::Vector3& dest, float speed );
  bool inActionRange( const Entity::Player& member, const Entity::Chara& target, float reach,
                      const CompanionNavigation& navigation );
  bool isCombat( int job );
  void persist( const std::string& path, const std::string& text );
}// namespace Sapphire::World::OfflinePartyDetail
