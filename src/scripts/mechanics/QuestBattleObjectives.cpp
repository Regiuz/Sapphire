#include <ScriptObject.h>

#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <Encounter/Encounter.h>
#include <Encounter/TimelinePack.h>
#include <Logging/Logger.h>
#include <Manager/ActionMgr.h>
#include <Territory/QuestBattle.h>
#include <Util/UtilMath.h>

using namespace Sapphire;
using namespace Sapphire::World::Encounter;

class QuestBattleObjectives : public ScriptAPI::MechanicScript
{
public:
  void wave( const nlohmann::json& args, TimelinePack& pack, EncounterPtr pEncounter )
  {
    auto pBattle = pEncounter->getTeriPtr()->getAsQuestBattle();
    if( !pBattle || pBattle->getState() != Event::Director::DutyInProgress )
      return;

    auto pPlayer = pBattle->getPlayerPtr();
    if( args.contains( "alsoSpawn" ) )
      for( const auto& event : args.at( "alsoSpawn" ) )
        pEncounter->notifyEvent( event.get< std::string >(), pPlayer );
    pEncounter->notifyEvent( args.at( "event" ).get< std::string >(), pPlayer );

    // Resolve both sides after the whole wave has spawned. A reinforcement can
    // arrive after its intended opponent has fallen.
    for( const auto& [ name, targets ] : args.at( "engage" ).items() )
    {
      auto pNpc = pack.getBNpcByRef( name, pEncounter );
      if( !pNpc )
      {
        Logger::error( "Quest battle {} cannot spawn {}", pBattle->getQuestBattleId(), name );
        pBattle->fail();
        return;
      }
      if( !pNpc->isAlive() )
        continue;

      for( const auto& target : targets )
      {
        Entity::CharaPtr pTarget;
        if( target == "player" )
          pTarget = pPlayer;
        else
          pTarget = pack.getBNpcByRef( target.get< std::string >(), pEncounter );

        if( !pTarget || !pTarget->isAlive() || pNpc->hateListHasActor( pTarget ) )
          continue;

        if( pNpc->getHateList().empty() )
          pNpc->aggro( pTarget );
        else
          pNpc->hateListAdd( pTarget, 1 );
      }
    }
  }

  void heal( const nlohmann::json& args, TimelinePack& pack, EncounterPtr pEncounter )
  {
    auto pBattle = pEncounter->getTeriPtr()->getAsQuestBattle();
    auto pCaster = pack.getBNpcByRef( args.at( "caster" ).get< std::string >(), pEncounter );
    if( !pBattle || !pCaster || !pCaster->isAlive() || pCaster->getCurrentAction() )
      return;

    if( args.value( "requireSafeCaster", false ) )
    {
      for( const auto& [ id, pNpc ] : pBattle->getBNpcs() )
      {
        if( pNpc->isAlive() && !pNpc->isFriendly( *pCaster ) && pNpc->hateListGetHighest() == pCaster )
          return;
      }
    }

    Entity::CharaPtr pLowest;
    auto threshold = args.at( "belowPercent" ).get< uint32_t >();
    for( const auto& name : args.at( "targets" ) )
    {
      Entity::CharaPtr pTarget;
      if( name == "player" )
        pTarget = pBattle->getPlayerPtr();
      else
        pTarget = pack.getBNpcByRef( name.get< std::string >(), pEncounter );
      if( !pTarget || !pTarget->isAlive() || pTarget->getHpPercent() >= threshold ||
          !pCaster->isFriendly( *pTarget ) || Common::Util::distance( pCaster->getPos(), pTarget->getPos() ) > 30.f )
        continue;

      pLowest = pTarget;
      threshold = pTarget->getHpPercent();
    }
    if( pLowest )
      actionMgr().handleTargetedAction( *pCaster, args.at( "actionId" ).get< uint32_t >(), pLowest->getId(), 0 );
  }

  void intermission( const nlohmann::json& args, TimelinePack& pack, EncounterPtr pEncounter )
  {
    if( auto pBattle = pEncounter->getTeriPtr()->getAsQuestBattle() )
    {
      pEncounter->removeBNpcs( true );
      if( args.contains( "weather" ) )
        pBattle->setWeatherOverride( static_cast< Common::Weather >( args.at( "weather" ).get< uint8_t >() ) );
      pBattle->playTransition( args.at( "scene" ).get< uint16_t >(), args.at( "sequence" ).get< uint8_t >(),
                               args.value( "warpRange", 0u ) );
    }
  }

  void finish( const nlohmann::json& args, TimelinePack& pack, EncounterPtr pEncounter )
  {
    if( auto pBattle = pEncounter->getTeriPtr()->getAsQuestBattle() )
    {
      // A scheduled victory can coincide with a protected actor dying on the same tick.
      if( args.contains( "requireAlive" ) )
      {
        auto pActor = pack.getBNpcByRef( args.at( "requireAlive" ).get< std::string >(), pEncounter );
        if( !pActor || !pActor->isAlive() )
        {
          pBattle->fail();
          return;
        }
      }
      if( args.contains( "weather" ) )
        pBattle->setWeatherOverride( static_cast< Common::Weather >( args.at( "weather" ).get< uint8_t >() ) );
      if( args.value( "failed", false ) || !pBattle->getPlayerPtr()->isAlive() )
        pBattle->fail();
      else
        pBattle->success( args.at( "scene" ).get< uint16_t >() );
    }
  }
};

EXPOSE_MECHANIC_SCRIPT(
  QuestBattleObjectives,
  MECHANIC_FUNCTION( wave ),
  MECHANIC_FUNCTION( heal ),
  MECHANIC_FUNCTION( intermission ),
  MECHANIC_FUNCTION( finish )
);
