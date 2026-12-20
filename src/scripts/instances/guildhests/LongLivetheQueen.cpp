#include <ScriptObject.h>
#include <Territory/Dungeon.h>
#include <Territory/InstanceContent.h>

using namespace Sapphire;

class LongLivetheQueen : public ScriptAPI::InstanceContentScript
{
public:
  LongLivetheQueen() : InstanceContentScript( 10012 ) {}

  void onInit( InstanceContent& instance ) override
  {
    instance.addEObj( "Entrance", 2001710, 4258415, 4258414, 5, { -715.850586f, 224.931900f, -41.878071f }, 1.f, 0.f, 0 );
    instance.getDungeon().load( "longLiveTheQueen" );
  }
};

EXPOSE_SCRIPT( LongLivetheQueen );
