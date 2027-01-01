#include "Regicide.h"
#include <Service.h>

#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <AI/Controller/Controller.h>
#include <Encounter/Encounter.h>
#include <Manager/QuestMgr.h>
#include <Territory/Territory.h>

namespace Sapphire::World::Regicide
{
  Entity::BNpcPtr start( Entity::Player& player, Sapphire::Territory& zone )
  {
    if( zone.getTerritoryTypeId() != 152 || player.getTerritoryId() != zone.getGuId() )
      return nullptr;

    if( auto existing = zone.getActiveBNpcByLayoutIdAndTriggerOwner( Layout, player.getId() ) )
    {
      if( existing->isAlive() && existing->getController() )
      {
        existing->getController()->followTarget( player.getId() );
        return existing;
      }
      zone.removeActor( existing );
    }

    Encounter::EncounterBNpc actor{};
    actor.layoutId = Layout;
    actor.baseId = 2482;
    // The layout calls him "tremulous moogle". BNPCNAME0 names him after the pier scene.
    actor.nameId = 2358;
    actor.type = Common::BNpcType::Friendly;
    actor.level = 50;

    auto guard = zone.createEncounterBNpc( actor, Layout, 50, player.getPos() );
    if( !guard || !guard->getController() )
      return nullptr;

    guard->setTriggerOwnerId( player.getId() );
    guard->setDirectorId( QuestId );
    guard->setQuestTriggerId( 4491855 );
    guard->setFlag( Entity::NoRoam | Entity::NoDeaggro | Entity::AutoAttackDisabled );
    guard->setInvincibilityType( Common::InvincibilityIgnoreDamage );
    guard->getController()->followTarget( player.getId() );

    zone.pushActor( guard );
    Common::Service< Manager::QuestMgr >::ref().trackEnemy( TrackQuestId, guard );

    return guard;
  }

  void leave( Entity::Player& player )
  {
    Common::Service< Manager::QuestMgr >::ref().clearEnemies( player.getId(), TrackQuestId );
  }
}
