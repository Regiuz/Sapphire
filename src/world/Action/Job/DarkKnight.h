#pragma once

#include "Arcanist.h"
#include <Math/CalcStats.h>
#include <Network/Util/PacketUtil.h>

namespace Sapphire::World::Action::DarkKnight
{
  using Common::ParamModifier;
  constexpr uint16_t Weapon = 742, Grit = 743, Price = 745, Darkside = 751, Arts = 752;
  constexpr uint16_t Living = 810, Walking = 811, UnleashReady = 814;

  inline bool canUse( Entity::Player& player, uint32_t id )
  {
    switch( id )
    {
      case 3625: return !player.hasStatusEffect( Grit );
      case 3626: return player.canReprisal( Common::Util::getTimeMs() );
      case 3630: case 3633: case 3634: case 3635: return player.hasStatusEffect( Darkside );
      case 3640: return !player.hasStatusEffectByFlag( Common::StatusEffectFlag::LockMovement );
      default: return true;
    }
  }

  inline void restore( Entity::Chara& player, int units )
  {
    player.restoreMP( Math::CalcStats::calculateMpCost( player, units ) );
  }

  // Resolve once per cast, including attacks that strike several enemies.
  inline bool enhance( Entity::Player& player, uint32_t id, ActionEntry& entry, bool combo, ActionResultBuilder& results )
  {
    if( id == 3626 ) player.setReprisalUntil( 0 );
    if( id == 3623 && combo ) restore( player, 10 );
    if( id == 3624 && traitLevel( player, Common::ClassJob::Darkknight ) >= 40 && Arcanist::roll( 30 ) )
      results.applyStatusEffectSelf( UnleashReady, 15000, 0, {}, Arcanist::buff, true );
    if( !player.hasStatusEffect( Arts ) )
    {
      if( id == 3643 ) restore( player, 10 );
      return false;
    }
    switch( id )
    {
      case 3627: if( !combo ) return false; break; // Enmity is snapshotted by the result builder.
      case 3630:
        for( auto& status : entry.statuses.caster )
        {
          status.id = 813;
          status.modifiers.push_back( { ParamModifier::Evasion, 20 } );
        }
        break;
      case 3632: entry.potency = 240; entry.comboPotency = 400; break;
      case 3633:
      {
        entry.potency = 250;
        auto& blind = entry.statuses.target.emplace_back();
        blind.id = 15;
        blind.duration = 15000;
        blind.flag = 32802;
        blind.statusRefreshPolicy = 1;
        break;
      }
      case 3634:
        for( auto& status : entry.statuses.caster ) status.id = 812;
        break;
      case 3641: break;
      case 3643: entry.potency = 450; break;
      default: return false;
    }
    player.removeSingleStatusEffectById( Arts );
    return true;
  }

  inline void parry( Entity::Player& player )
  {
    const auto level = traitLevel( player, Common::ClassJob::Darkknight );
    if( level >= 22 ) player.setReprisalUntil( Common::Util::getTimeMs() + 5000 );
    if( level >= 36 && player.getRecastGroup( 1 ) > 0 && Arcanist::roll( 30 ) )
    {
      player.setRecastGroup( 1, 0.f );
      Network::Util::Packet::sendRecastGroups( player );
    }
  }

  inline void survive( const Entity::CharaPtr& target, uint32_t& damage )
  {
    const auto hp = target->getHp();
    if( !hp || damage < hp ) return;
    if( target->hasStatusEffect( Living ) )
    {
      target->removeSingleStatusEffectById( Living );
      Common::Service< Manager::StatusEffectMgr >::ref().applyStatusEffectSelf(
        target, Walking, 10000, 0, {}, 32770, false );
    }
    if( target->hasStatusEffect( Walking ) ) damage = hp - 1;
  }
}
