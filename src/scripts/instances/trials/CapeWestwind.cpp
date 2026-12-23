#include <ScriptObject.h>
#include <Territory/Dungeon.h>
#include <Territory/InstanceContent.h>
#include <Actor/EventObject.h>

using namespace Sapphire;

class CapeWestwind : public Sapphire::ScriptAPI::InstanceContentScript
{
public:
  CapeWestwind() : Sapphire::ScriptAPI::InstanceContentScript( 20007 )
  { }

  void onInit( InstanceContent& instance ) override
  {
    Entity::EventObjectPtr pEObj;

    pEObj = instance.addEObj( "Exit", 2000605, 0, 4263086, 4, { -715.942383f, 69.420113f, -830.370300f }, 1.000000f, 0.000000f, 0 );
    pEObj = instance.addEObj( "Entrance", 2000604, 4262798, 4263088, 5, { -677.634888f, 64.116386f, -803.174927f }, 1.000000f, 0.000000f, 0 );
    instance.getDungeon().load( "capeWestwind" );
  }

  void onTalk( InstanceContent& instance, Entity::Player& player, Entity::EventObject& eobj, uint32_t eventId ) override
  {
    instance.getDungeon().interact( player, eobj );
  }
};

EXPOSE_SCRIPT( CapeWestwind );
