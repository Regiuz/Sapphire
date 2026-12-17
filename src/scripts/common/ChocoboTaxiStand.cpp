#include <algorithm>
#include <Actor/Player.h>
#include <Exd/ExdData.h>
#include <Manager/EventMgr.h>
#include <ScriptObject.h>
#include <Service.h>
#include <Territory/InstanceObjectCache.h>
#include <DatCategories/InstanceObjectParser.h>

using namespace Sapphire;

class ChocoboTaxiStand : public ScriptAPI::EventScript
{
public:
  ChocoboTaxiStand() : EventScript( 0x00120000 )
  {
  }

  void onTalk( uint32_t eventId, Entity::Player& player, uint64_t actorId ) override
  {
    auto& exd = Common::Service< Data::ExdData >::ref();
    auto& objects = Common::Service< InstanceObjectCache >::ref();
    auto pNpcs = objects.getAllENpc( player.getTerritoryTypeId() );
    if( !pNpcs || !exd.getRow< Excel::ChocoboTaxiStand >( eventId ) )
      return;

    auto it = pNpcs->find( static_cast< uint32_t >( actorId ) );
    if( it == pNpcs->end() )
      return;

    auto pNpc = exd.getRow< Excel::ENpcBase >( it->second->header.BaseId );
    if( !pNpc )
      return;

    const auto& handlers = pNpc->data().EventHandler;
    if( std::none_of( std::begin( handlers ), std::end( handlers ),
                      [ eventId ]( const auto& handler ) { return handler.EventHandler == eventId; } ) )
      return;

    // Scene 0 selects the tutorial and first-visit greeting from its first argument.
    const auto& levels = player.getClassArray();
    const bool registered = *std::max_element( levels.begin(), levels.end() ) >= 10 &&
                            player.registerChocoboTaxiStand( static_cast< uint16_t >( eventId ) );
    eventMgr().playScene( player, eventId, 0, HIDE_HOTBAR, { registered ? 1u : 0u } );
  }
};

EXPOSE_SCRIPT( ChocoboTaxiStand );
