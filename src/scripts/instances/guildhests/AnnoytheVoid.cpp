#include <ScriptObject.h>
#include <Territory/InstanceContent.h>
#include <Actor/EventObject.h>
#include <Territory/Dungeon.h>

using namespace Sapphire;

class AnnoytheVoid : public Sapphire::ScriptAPI::InstanceContentScript
{
public:
  AnnoytheVoid() : Sapphire::ScriptAPI::InstanceContentScript( 10010 )
  { }

  void onInit( InstanceContent& instance ) override
  {
    instance.addEObj( "Blueflame", 2001709, 0, 4127684, 4, { 212.863602f, 76.055717f, -263.921509f }, 1.000000f, 0.000000f, 0 );
    instance.addEObj( "Blueflame_1", 2001736, 0, 4127685, 4, { 206.504593f, 77.472130f, -268.054993f }, 1.000000f, 0.000000f, 0 );
    instance.addEObj( "Blueflame_2", 2001737, 0, 4127686, 4, { 204.448807f, 76.131027f, -274.920990f }, 1.000000f, 0.000000f, 0 );
    instance.addEObj( "Entrance", 2001710, 4127721, 4127718, 5, { 243.772705f, 76.571930f, -296.237213f }, 1.000000f, 0.000000f, 0 );
    for( unsigned i = 0; i < 3; ++i )
      instance.addEObj( "HoundFire" + std::to_string( i ), 2001709, 0, 0, 4,
                        { 212.f, 73.f, -273.f }, 1.f, 0.f, 0 )->setHidden( true );
    instance.getDungeon().load( "annoyTheVoid" );
  }

  void onTalk( InstanceContent& instance, Entity::Player& player, Entity::EventObject& eobj, uint32_t eventId ) override
  {
    instance.getDungeon().interact( player, eobj );
  }
};

EXPOSE_SCRIPT( AnnoytheVoid );
