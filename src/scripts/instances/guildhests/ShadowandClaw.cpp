#include <ScriptObject.h>
#include <Territory/Dungeon.h>
#include <Territory/InstanceContent.h>

using namespace Sapphire;

class ShadowandClaw : public ScriptAPI::InstanceContentScript
{
public:
  ShadowandClaw() : InstanceContentScript( 10011 ) {}

  void onInit( InstanceContent& instance ) override
  {
    instance.addEObj( "Entrance", 2001710, 4253304, 4253303, 5, { 472.464294f, 233.528000f, 314.058502f }, 1.f, 0.f, 0 );
    instance.getDungeon().load( "shadowAndClaw" );
  }
};

EXPOSE_SCRIPT( ShadowandClaw );
