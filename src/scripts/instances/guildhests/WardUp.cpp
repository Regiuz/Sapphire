#include <ScriptObject.h>
#include <Territory/Dungeon.h>
#include <Territory/InstanceContent.h>

using namespace Sapphire;

class WardUp : public ScriptAPI::InstanceContentScript
{
public:
  WardUp() : InstanceContentScript( 10013 ) {}

  void onInit( InstanceContent& instance ) override
  {
    instance.addEObj( "Entrance", 2001710, 4265606, 4265604, 5, { 562.363892f, -9.311770f, -685.115173f }, 0.991760f, 0.000048f, 0 );
    instance.getDungeon().load( "wardUp" );
  }
};

EXPOSE_SCRIPT( WardUp );
