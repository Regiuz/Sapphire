#include "AdditionalActions.h"

#include "Actor/Player.h"
#include "xiv_offline/OfflineParty.h"
#include <Exd/ExdData.h>
#include <Service.h>
#include <algorithm>

namespace Sapphire::World::Action::AdditionalActions
{
  namespace
  {
    auto& exd()
    {
      return Common::Service< Data::ExdData >::ref();
    }

    size_t slotCount( const Excel::ClassJob& job, uint8_t level )
    {
      auto pGrowth = exd().getRow< Excel::ParamGrow >( level );
      if( !pGrowth )
        return 0;

      const auto count = pGrowth->data().ApplyAction;
      return std::min< size_t >( job.JobIndex ? count / 2 : count, Common::ARRSIZE_BORROWACTION );
    }

    bool allowed( uint8_t job, uint8_t category )
    {
      auto pCategory = exd().getRow< Excel::ClassJobCategory >( category );
      return pCategory && job < std::size( pCategory->data().ClassJob ) && pCategory->data().ClassJob[ job ];
    }

    bool learned( Entity::Player& player, const Excel::Action& action )
    {
      if( !action.Reward )
        return true;
      if( action.Reward > UINT16_MAX )
        return player.isQuestCompleted( action.Reward );

      return player.hasReward( static_cast< Common::UnlockEntry >( action.Reward ) );
    }

    bool canBorrow( Entity::Player& player, const Excel::ClassJob& job, uint32_t actionId )
    {
      const auto current = static_cast< uint8_t >( player.getClass() );
      const auto eligible = [ & ]( int8_t source, uint8_t level, uint8_t category ) {
        return source > 0 && source != current && source != job.MainClass && allowed( current, category ) &&
               player.getLevelForClass( static_cast< Common::ClassJob >( source ) ) >= level;
      };

      if( actionId > 100000 )
      {
        auto pAction = exd().getRow< Excel::CraftAction >( actionId );
        if( !pAction )
          return false;
        const auto& action = pAction->data();
        return eligible( action.ClassJob, action.Lv, action.UseClassJob );
      }

      auto pAction = exd().getRow< Excel::Action >( actionId );
      if( !pAction )
        return false;
      const auto& action = pAction->data();
      return eligible( action.UseClassJob, action.Level, action.ClassJobCategory ) && learned( player, action );
    }
  }// namespace

  bool update( Entity::Player& player, uint32_t mode, uint32_t slot, uint32_t value )
  {
    auto pJob = exd().getRow< Excel::ClassJob >( static_cast< uint8_t >( player.getClass() ) );
    if( !pJob || pJob->data().WorkIndex < 0 || pJob->data().WorkIndex >= Common::ARRSIZE_CLASSJOB ||
        mode > 1 || slot >= Common::ARRSIZE_BORROWACTION )
      return false;

    const auto& job = pJob->data();
    // Companion slots are rebuilt on every sync. A real player's hidden
    // slots stay saved and are filtered by canUse until the cap lifts.
    const auto count = slotCount( job, OfflineParty::isCompanion( player.getId() ) ?
                                       player.getEffectiveLevel() : player.getLevel() );
    auto& actions = player.getBorrowAction();
    if( mode == 1 )
    {
      if( slot >= count || value >= count )
        return false;

      std::swap( actions[ slot ], actions[ value ] );
      return true;
    }

    // Clearing a hidden slot is valid even after the available slot count drops.
    if( value && ( slot >= count || !canBorrow( player, job, value ) ||
                   ( actions[ slot ] != value && std::find( actions.begin(), actions.end(), value ) != actions.end() ) ) )
      return false;

    player.setBorrowAction( static_cast< uint8_t >( slot ), value );
    return true;
  }

  bool canUse( Entity::Player& player, uint32_t actionId )
  {
    auto pAction = exd().getRow< Excel::Action >( actionId );
    if( !pAction )
      return false;

    const auto& action = pAction->data();
    // The party gauge checks the exact ClassJob row and charged tier at cast start.
    if( action.Category == static_cast< uint8_t >( Common::ActionCategory::LimitBreak ) )
      return true;
    if( action.UseClassJob <= 0 )
      return true;

    const auto current = static_cast< uint8_t >( player.getClass() );
    auto pJob = exd().getRow< Excel::ClassJob >( current );
    if( !pJob || pJob->data().WorkIndex < 0 || pJob->data().WorkIndex >= Common::ARRSIZE_CLASSJOB )
      return false;

    const auto& job = pJob->data();
    if( action.UseClassJob == current || action.UseClassJob == job.MainClass )
      return player.getEffectiveLevel() >= action.Level && allowed( current, action.ClassJobCategory ) && learned( player, action );

    if( !canBorrow( player, job, actionId ) )
      return false;

    auto& actions = player.getBorrowAction();
    auto end = actions.begin() + slotCount( job, player.getEffectiveLevel() );
    return std::find( actions.begin(), end, actionId ) != end;
  }
}// namespace Sapphire::World::Action::AdditionalActions
