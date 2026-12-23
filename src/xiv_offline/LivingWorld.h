#pragma once

#include <ForwardsZone.h>
#include <set>
#include <string>

namespace Sapphire::World
{
  struct VisitorRules;
  namespace AdventurerLife { struct CompanyView; struct Enlistment; }
  namespace Manager { class FateSmokeTest; }

  class LivingWorld
  {
  public:
    static void update( Entity::Player& owner, uint64_t tickCount );
    static void logout( Entity::Player& owner );

    static bool companyInfo( Entity::Player& owner, const std::string& tag, bool history );
    static bool reservedCompanyName( const std::string& name );
    static bool isVisitor( uint32_t id );

    // Stable one-based adventurer slots are shared by visitors and matched guests.
    static const AdventurerLife::CompanyView* companyForSlot( uint16_t slot );
    static AdventurerLife::Enlistment enlistment( uint16_t slot );
    static const AdventurerLife::CompanyView* companyProfile( const Entity::Player& owner, uint32_t entityId, uint64_t characterId );
    static void setCompanyTag( uint8_t ( &tag )[ 6 ], uint16_t slot );

    static Entity::PlayerPtr inspect( const Entity::Player& owner, uint32_t entityId );
    static Entity::PlayerPtr findByCharacterId( const Entity::Player& owner, uint64_t characterId );
    static void credit( Entity::Player& visitor, Entity::BNpc& mob );
    static void addActionTargets( Entity::Chara& source, std::set< Entity::GameObjectPtr >& targets );
    static bool canResolveAction( Entity::Chara& source, Entity::Chara& target );

  private:
    friend class OfflinePartyTest;
    friend class Manager::FateSmokeTest;

    static void simulate( Entity::Player& owner, uint64_t tickCount, const VisitorRules& rules );
    static Entity::PlayerPtr visitor( const Entity::Player& owner, size_t slot );
  };
}// namespace Sapphire::World
