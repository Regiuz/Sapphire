#pragma once

#include "Arcanist.h"
#include <Actor/BNpc.h>
#include <Actor/SummonedPet.h>

namespace Sapphire::World::Action::Machinist
{
  constexpr uint16_t Reassembled = 851, Rapid = 853, Gauss = 858, Ammo = 862;
  inline bool shot( uint32_t id ) { return id >= 2866 && id <= 2873 && id != 2867; }
  inline bool turretOrder( uint32_t id ) { return id == 2885 || id == 2889 || id == 3487; }
  inline bool special( uint32_t id )
  {
    return turretOrder( id ) || id == 2864 || id == 2865 || id == 2867 || id == 2879 || id == 2881;
  }

  inline bool canUse( Entity::Player& player, uint32_t id )
  {
    if( id == 2874 || id == 2890 ) return player.hasStatusEffect( Gauss );
    if( id == 2864 || id == 2865 )
      return Entity::SummonedPet::select( player, id ) && !player.getCurrentMount();
    if( !turretOrder( id ) ) return true;
    auto pet = player.summon().actor( player );
    return player.summon().turret() && pet && pet->isAlive() &&
           ( id != 2889 || pet->hasStatusEffect( 852 ) || player.getMp() );
  }

  inline void execute( Entity::Player& player, uint32_t id, const Common::Vector3& pos, ActionResultBuilder& results )
  {
    auto caster = player.getAsChara();
    if( id == 2864 || id == 2865 )
    {
      player.summon().deploy( player, id, pos );
      results.setCastPosition( pos, player.getRotUInt16() );
    }
    else if( id == 3487 ) player.summon().dismiss( player );
    else if( turretOrder( id ) )
    {
      auto pet = player.summon().actor( player );
      if( !pet ) return;
      auto target = pet->getAsChara();
      if( id == 2889 && pet->hasStatusEffect( 852 ) ) pet->removeSingleStatusEffectById( 852 );
      else results.applyStatusEffect( target, id == 2889 ? 852 : 688, id == 2889 ? 0 : 20000,
                                      0, {}, id == 2889 ? 32773 : 32769, false, true );
      results.sendActionResults( { target } );
      return;
    }
    else if( id == 2881 )
      results.applyStatusEffectSelf( Rapid, 15000, player.getEffectiveLevel() >= 44 ? 3 : 2, {}, Arcanist::buff, true );
    else
    {
      auto old = player.getStatusEffectById( Ammo );
      const int count = id == 2867 ? 5 : std::min( 5, ( old ? old->getParam() : 0 ) + 1 );
      if( old ) results.replaceStatusEffectSelf( old, Ammo, 30000, count, {}, Arcanist::buff );
      else results.applyStatusEffectSelf( Ammo, 30000, count, {}, Arcanist::buff, true );
      if( id == 2879 ) results.restoreTP( caster, 30 );
    }
    results.sendActionResults( { caster } );
  }

  inline void spend( Entity::Player& player, uint16_t status )
  {
    auto effect = player.getStatusEffectById( status );
    if( !effect ) return;
    if( effect->getParam() <= 1 ) player.removeSingleStatusEffectById( status );
    else
    {
      effect->setParam( effect->getParam() - 1 );
      player.sendStatusEffectUpdate();
    }
  }

  inline bool fire( Entity::Player& player, uint32_t id, ActionEntry& entry, uint64_t target, uint16_t& potency )
  {
    player.summon().aim( target );
    if( player.hasStatusEffect( Ammo ) )
    {
      potency += 20;
      spend( player, Ammo );
      if( id == 2866 || id == 2868 )
        for( auto& proc : entry.statuses.caster ) proc.chance = 100;
    }
    spend( player, Rapid );
    const bool critical = player.hasStatusEffect( Reassembled );
    if( critical ) player.removeSingleStatusEffectById( Reassembled );
    return critical;
  }
}
