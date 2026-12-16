#include <ScriptObject.h>
#include <Territory/InstanceContent.h>
#include <Encounter/Encounter.h>
#include <Actor/Player.h>

using namespace Sapphire;
using namespace Sapphire::World::Encounter;

class TheBowlofEmbers : public Sapphire::ScriptAPI::InstanceContentScript
{
public:

  TheBowlofEmbers() : Sapphire::ScriptAPI::InstanceContentScript( 20001 )
  {}

  void onInit( InstanceContent& instance ) override
  {
    instance.addEObj( "Entrance", 2000182, 4177874, 4177871, 5, { -16.000000f, 0.000000f, 0.000000f }, 1.000000f, 0.000000f, 0 );

    auto instanceContent = instance.shared_from_this()->getAsInstanceContent();
    auto director = std::static_pointer_cast< Event::Director >( instanceContent );

    auto def = EncounterDefinition::load( "trials/IfritNormal" );

    auto pEncounter = std::make_shared< World::Encounter::Encounter >( instanceContent, director, def );
    instance.setControllerEncounter( pEncounter );
    pEncounter->init();
  }

  void onReset( InstanceContent& instance ) override
  {
  }

  void onUpdate( InstanceContent& instance, uint64_t tickCount ) override
  {
    auto pEncounter = instance.getControllerEncounter();
    if( pEncounter )
    {
      if( pEncounter->getStatus() == EncounterStatus::SUCCESS )
        return;
      pEncounter->update( tickCount );
      if( pEncounter->getStatus() == EncounterStatus::SUCCESS )
      {
        instance.setState( InstanceContentState::DutyFinished );
        return;
      }

      auto deadPlayers = 0;
      for( const auto& player : instance.getPlayers() )
      {
        if( player.second->getHp() != 0 )
          break;

        ++deadPlayers;
      }

      if( deadPlayers && deadPlayers == instance.getInstancePlayerCount() )
      {
        instance.setState( InstanceContentState::DutyReset );
      }
    }
  }

  void onStateChange( InstanceContent& instance, InstanceContentState oldState, InstanceContentState newState ) override
  {
    switch( newState )
    {
      case InstanceContentState::DutyFinished:
      {
        instance.addEObj( "Exit", 2000139, 0, 4177870, 4, { 16.000000f, 0.000000f, 0.000000f }, 1.000000f, 0.000000f, 0 );
        break;
      }
      default:
        break;
    }
  }

  void onEnterTerritory( InstanceContent& instance, Entity::Player& player, uint32_t eventId, uint16_t param1,
                         uint16_t param2 ) override
  {
  }
};

EXPOSE_SCRIPT( TheBowlofEmbers );
