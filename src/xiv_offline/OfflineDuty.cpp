#include "OfflineDuty.h"
#include "OfflineParty.h"
#include "OfflinePartyInternal.h"

#include <Exd/ExdData.h>
#include <Service.h>
#include <algorithm>
#include <numeric>

#include "Actor/Player.h"
#include "Manager/PartyMgr.h"

using namespace Sapphire;
using namespace Sapphire::World;

uint8_t DutyParty::size() const
{
  return tanks + healers + damage;
}

std::string OfflineDuty::selectParty( Entity::Player& player, uint32_t conditionId, bool undersized, DutyParty& party )
{
  using namespace OfflinePartyDetail;
  party = {};
  auto& exd = Common::Service< Data::ExdData >::ref();
  auto pCondition = exd.getRow< Excel::ContentFinderCondition >( conditionId );
  if( !pCondition )
    return "Unknown duty.";
  const auto& condition = pCondition->data();
  auto pType = exd.getRow< Excel::ContentMemberType >( condition.ContentMemberType );
  const bool soloAlliance = condition.InstanceContentId == 50001;
  const bool raid = condition.InstanceContentId >= 30000 && condition.InstanceContentId < 40000 &&
                    pType && pType->data().PartyCount == 3 && pType->data().PartyMemberCount == 8;
  if( !pType || !pType->data().PartyMemberCount || pType->data().PartyMemberCount > 8 ||
      ( pType->data().PartyCount != 1 && !raid && !soloAlliance ) )
    return "This duty requires more than one party.";

  const auto& type = pType->data();
  const bool freeRole = soloAlliance || undersized || condition.FreeRole || !( type.TankCount + type.HealerCount + type.AttackerCount + type.RangeCount );
  auto add = [ & ]( const Entity::Player& member ) {
    if( party.size() == type.PartyMemberCount )
      return false;
    switch( member.getRole() )
    {
      case Common::Role::Tank:
        if( !freeRole && party.tanks >= type.TankCount )
          return false;
        ++party.tanks;
        break;
      case Common::Role::Healer:
        if( !freeRole && party.healers >= type.HealerCount )
          return false;
        ++party.healers;
        break;
      case Common::Role::Melee:
      case Common::Role::RangedPhysical:
      case Common::Role::RangedMagical:
        if( !freeRole && party.damage >= type.AttackerCount + type.RangeCount )
          return false;
        ++party.damage;
        break;
      default:
        return false;
    }
    return true;
  };

  if( !add( player ) )
    return "Change to an eligible combat job.";
  const auto it = rosters.find( player.getCharacterId() );
  if( it != rosters.end() && it->second.inDuty )
    return "You are already entering a duty.";
  if( soloAlliance )
  {
    if( undersized )
      return "This duty cannot be entered undersized.";
    if( player.getPartyId() )
      return "Leave your party before entering this duty.";
    if( player.getLevel() < 50 )
      return "Your job level is too low for this duty.";
    if( !player.getGc() )
      return "You must join a Grand Company to enter this duty.";
    return {};
  }
  if( player.getPartyId() )
  {
    auto pParty = Common::Service< Manager::PartyMgr >::ref().getParty( player.getPartyId() );
    if( !pParty || pParty->LeaderId != player.getId() || it == rosters.end() || it->second.party != player.getPartyId() )
      return "Register as the leader of your companion party.";

    // Give called preferences priority, then fill missing roles in slot order.
    const auto& companions = it->second.companions;
    const auto preferred = readParties( player.getCharacterId() ).preferred( type.PartyMemberCount );
    std::array< size_t, OfflineRoster::suggestions.size() > order{};
    std::iota( order.begin(), order.end(), 0 );
    std::stable_partition( order.begin(), order.end(), [ preferred ]( size_t i ) {
      return ( preferred & ( 1u << i ) ) != 0;
    } );
    size_t called = 0;
    for( size_t i : order )
    {
      const auto& companion = companions[ i ];
      auto pMember = companion.pActor;
      if( !pMember || pMember->getPartyId() != player.getPartyId() )
        continue;

      ++called;
      party.calledSlots |= 1u << i;
      if( !pMember->isAlive() || pMember->isInCombat() || player.getLevel() < condition.LevelMin ||
          ( !undersized && pMember->getItemLevel() < condition.ItemLevel ) )
        continue;
      if( add( *pMember ) )
        party.slots |= 1u << i;
    }
    if( called + 1 != pParty->PartyCount )
      return "Only companions can join an offline duty.";
  }

  if( undersized )
    return {};

  // Build a repeatable reservation for queue validation. Choose actual adventurers
  // only on entry so withdrawing never changes the field party or visitor history.
  party.level = condition.LevelMin;
  const unsigned capacity = type.PartyMemberCount;
  const unsigned tanks = freeRole ? capacity / 4 : type.TankCount;
  const unsigned healers = freeRole ? capacity / 4 : type.HealerCount;
  if( !freeRole && tanks + healers + type.AttackerCount + type.RangeCount != capacity )
    return "Invalid duty role requirements.";

  if( party.size() == capacity && !raid )
    return {};

  const size_t fieldSlots = OfflineRoster::suggestions.size();
  party.guestRoles.resize( fieldSlots + ( raid ? 2 * capacity : 0 ) );
  // Prefer empty slots. An incompatible called member can be held in reserve
  // even when all seven field slots are occupied.
  for( bool reserved : { false, true } )
  {
    for( size_t i = 0; i < fieldSlots && party.size() < capacity; ++i )
    {
      const auto bit = 1u << i;
      if( ( party.slots & bit ) || ( ( party.calledSlots & bit ) != 0 ) != reserved )
        continue;
      if( party.tanks < tanks )
      {
        party.guestRoles[ i ] = OfflineRoster::Tank;
        ++party.tanks;
      }
      else if( party.healers < healers )
      {
        party.guestRoles[ i ] = OfflineRoster::Healer;
        ++party.healers;
      }
      else
      {
        party.guestRoles[ i ] = OfflineRoster::Damage;
        ++party.damage;
      }
    }
  }
  for( size_t i = fieldSlots; i < party.guestRoles.size(); ++i )
  {
    const auto index = ( i - fieldSlots ) % capacity;
    party.guestRoles[ i ] = index < tanks ? OfflineRoster::Tank :
                            index < tanks + healers ? OfflineRoster::Healer : OfflineRoster::Damage;
  }
  return {};
}
