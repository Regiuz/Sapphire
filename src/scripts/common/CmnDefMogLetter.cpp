#include <ScriptObject.h>
#include <Actor/Player.h>

using namespace Sapphire;

class CmnDefMogLetter :
  public Sapphire::ScriptAPI::EventScript
{
public:
  CmnDefMogLetter() :
    Sapphire::ScriptAPI::EventScript( 720898 )
  {
  }

  void onTalk( uint32_t eventId, Entity::Player& player, uint64_t actorId ) override
  {
    eventMgr().playScene( player, eventId, 1, HIDE_HOTBAR | NO_DEFAULT_CAMERA );
  }
};

EXPOSE_SCRIPT( CmnDefMogLetter );