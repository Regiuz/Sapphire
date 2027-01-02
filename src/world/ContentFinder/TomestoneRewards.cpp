#include "TomestoneRewards.h"
#include "Actor/Player.h"
#include <Database/DatabaseDef.h>
#include <Network/Util/PacketUtil.h>
#include <Service.h>
#include <algorithm>

namespace Sapphire::World::Tomestones
{
  void award( Entity::Player& player, Rewards amounts, uint64_t unixSeconds )
  {
    using Currency = Common::CurrencyType;
    if( !amounts.poetics && !amounts.esoterics && !amounts.lore )
      return;

    // Duty sync must not hide a character's eligibility.
    if( player.getLevel() < 50 )
      return;
    if( player.getLevel() < 60 )
      amounts.esoterics = amounts.lore = 0;

    // Serialize the weekly allowance with the balances. Spending Lore never
    // restores weekly allowance, and only the amount actually credited counts.
    uint32_t cap = 0;
    if( amounts.lore )
    {
      const auto lore = Common::Service< Data::ExdData >::ref().getRow< Excel::Tomestones >( 4 );
      if( !lore || !lore->data().WeeklyCap )
      {
        Logger::error( "Missing weekly cap for Allagan tomestones of lore" );
        amounts.lore = 0;
      }
      else
        cap = lore->data().WeeklyCap;
    }
    const auto period = week( unixSeconds );
    player.commitChange( [&]( Db::Transaction& tx )
    {
      const auto where = fmt::format( " WHERE CharacterId = {} AND storageId = {}",
                                      player.getCharacterId(), static_cast< uint16_t >( Common::Currency ) );
      auto row = tx.queryOne( "SELECT lore_week, lore_earned FROM charaitemcurrency" + where + " FOR UPDATE" );
      if( !row )
        return false;

      const auto give = [&]( Currency type, uint32_t amount, const char* name )
      {
        if( !amount )
          return 0u;
        const auto earned = player.addEarnedCurrency( type, amount, 2000 );
        player.afterCommit( [&player, earned, name]
        {
          Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage,
            earned ? fmt::format( "You obtain {} Allagan tomestones of {}.", earned, name ) :
                     fmt::format( "You cannot carry any more Allagan tomestones of {}.", name ) );
        } );
        return earned;
      };
      give( Currency::TomestonePoet, amounts.poetics, "poetics" );
      give( Currency::TomestoneEso, amounts.esoterics, "esoterics" );
      if( amounts.lore )
      {
        const auto used = row->get< uint32_t >( 1 ) == period ? row->get< uint32_t >( 2 ) : 0u;
        const auto remaining = used >= cap ? 0u : cap - used;
        const auto earned = give( Currency::TomestoneLore, std::min( amounts.lore, remaining ), "lore" );
        if( earned )
          tx.execute( fmt::format( "UPDATE charaitemcurrency SET lore_week = {}, lore_earned = {}", period, used + earned ) + where );
        if( used + earned >= cap )
          player.afterCommit( [&player]
          {
            Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage,
              "You have reached the weekly limit for Allagan tomestones of lore." );
          } );
      }
      return true;
    } );
  }
}
