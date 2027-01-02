#include <ScriptObject.h>
#include <Actor/Player.h>
#include <Exd/ExdData.h>
#include <Manager/WarpMgr.h>
#include <Territory/InstanceObjectCache.h>
#include <Territory/Territory.h>

using namespace Sapphire;

namespace Excel
{
  // ExdData infers the client sheet name from the type name.
  struct Aethernet : AethernetStruct {};
}

class HousingAethernet : public ScriptAPI::EventScript
{
public:
  HousingAethernet() : EventScript( 0x001E0000 ) {}

  void onTalk( uint32_t eventId, Entity::Player& player, uint64_t actorId ) override
  {
    const auto ward = player.getTerritoryId();
    const auto district = player.getTerritoryTypeId();
    if( !teriMgr().isHousingTerritory( district ) )
      return;

    eventMgr().playScene( player, eventId, 0, HIDE_HOTBAR | NO_DEFAULT_CAMERA,
      [ this, eventId, ward, district ]( Entity::Player& player, const Event::SceneResult& result ) {
        if( result.errorCode || player.getTerritoryId() != ward || player.getTerritoryTypeId() != district ||
            result.numOfResults > result.results.size() || player.hasCondition( Common::PlayerCondition::BetweenAreas ) )
          return;

        uint32_t rowId = 0;
        if( result.numOfResults == 1 )
          rowId = result.getResult( 0 );
        else if( result.numOfResults == 2 && ( result.getResult( 0 ) == 1 || result.getResult( 0 ) == 4 ) )
          rowId = result.getResult( 1 );

        // The 3.3 menu returns the full Aethernet key (e.g. 0x001E0007).
        // Qualify legacy short indices without accepting keys from other sheets.
        if( rowId <= UINT16_MAX )
          rowId += getId();
        if( rowId == getId() || ( rowId & 0xFFFF0000u ) != getId() )
          return;

        auto zone = teriMgr().getTerritoryByGuId( ward );
        if( !zone || zone->getTerritoryTypeId() != district )
          return;
        auto destination = exdData().getRow< Excel::Aethernet >( rowId );
        if( !destination )
          return;
        auto landing = instanceObjectCache().getPopRangeInfo( destination->data().PopRange );
        if( !landing || landing->m_territoryTypeId != district )
          return;

        eventMgr().eventFinish( player, eventId, 1 );
        warpMgr().requestLocalAethernet( player, landing->m_pos, landing->m_rotation );
      } );
  }
};

EXPOSE_SCRIPT( HousingAethernet );
