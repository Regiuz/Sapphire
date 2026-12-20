#include <ScriptObject.h>
#include <Territory/Dungeon.h>
#include <Territory/InstanceContent.h>

using namespace Sapphire;

class SolemnTrinity : public ScriptAPI::InstanceContentScript
{
public:
  SolemnTrinity() : InstanceContentScript( 10014 ) {}

  void onInit( InstanceContent& instance ) override
  {
    instance.addEObj( "Entrance", 2001710, 4269167, 4269166, 5, { 545.484802f, 21.838400f, -559.567322f }, 0.991760f, 0.000048f, 0 );
    instance.getDungeon().load( "solemnTrinity" );
  }
};

EXPOSE_SCRIPT( SolemnTrinity );
