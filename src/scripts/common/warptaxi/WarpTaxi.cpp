#include <ScriptObject.h>
#include <Actor/Player.h>

#include "Territory/InstanceObjectCache.h"
#include "Territory/Territory.h"

#include <Exd/ExdData.h>
#include <Manager/PlayerMgr.h>
#include <Service.h>

using namespace Sapphire;

class WarpTaxi : public Sapphire::ScriptAPI::EventScript
{
public:
  WarpTaxi() :
    Sapphire::ScriptAPI::EventScript( 0x00020000 )
  {
  }

  void onTalk( uint32_t eventId, Entity::Player& player, uint64_t actorId ) override
  {
    auto pWarp = exdData().getRow< Excel::Warp >( eventId );
    if( !pWarp )
      return;

    auto qualifiedPreResult = [ this, range = pWarp->data().PopRange ]( Entity::Player& player, const Event::SceneResult& result ) {
      if( !result.errorCode && result.getResult( 0 ) == 1 )
        warpMgr().requestPopRange( player, Common::WARP_TYPE_TOWN_TRANSLATE, range );
    };

    eventMgr().playScene( player, eventId, 0, HIDE_HOTBAR, { 1 }, qualifiedPreResult );
  }
};

EXPOSE_SCRIPT( WarpTaxi );
