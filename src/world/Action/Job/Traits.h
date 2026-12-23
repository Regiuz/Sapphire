#pragma once

#include <Actor/Chara.h>
#include <Exd/ExdData.h>
#include <Service.h>
#include <Action/ActionLut.h>

namespace Sapphire::World::Action
{
  // A borrowed action never confers its source class's traits.
  inline uint8_t traitLevel( const Entity::Chara& actor, Common::ClassJob owner )
  {
    if( !actor.isPlayer() )
      return 0;
    const auto current = actor.getClass();
    if( current == owner )
      return actor.getEffectiveLevel();
    const auto job = Common::Service< Data::ExdData >::ref().getRow< Excel::ClassJob >( static_cast< uint8_t >( current ) );
    return job && job->data().MainClass == static_cast< uint8_t >( owner ) ? actor.getEffectiveLevel() : 0;
  }

  // Change only the copy belonging to this cast. Durations and recasts are in milliseconds.
  inline void applyActionTraits( const Entity::Chara& actor, uint32_t id, ActionEntry& entry, uint32_t& recast )
  {
    using Common::ClassJob;
    using Common::ParamModifier;
    const auto duration = []( auto& statuses, uint16_t statusId, uint32_t ms ) {
      for( auto& status : statuses )
        if( status.id == statusId )
          status.duration = ms;
    };
    const auto modifier = []( auto& statuses, ParamModifier key, int value ) {
      for( auto& status : statuses )
        for( auto& mod : status.modifiers )
          if( mod.modifier == key )
            mod.value = value;
    };
    auto& self = entry.statuses.caster;
    auto& target = entry.statuses.target;
    switch( id )
    {
      case 16: if( traitLevel( actor, ClassJob::Gladiator ) >= 36 ) duration( target, 2, 6000 ); break;
      case 21: if( traitLevel( actor, ClassJob::Gladiator ) >= 40 ) modifier( target, ParamModifier::StrengthPercent, -10 ); break;
      case 32: if( traitLevel( actor, ClassJob::Marauder ) >= 14 ) recast = 90000; break;
      case 33: if( traitLevel( actor, ClassJob::Marauder ) >= 28 ) duration( target, 244, 30000 ); break;
      case 34: if( traitLevel( actor, ClassJob::Marauder ) >= 20 ) duration( self, 84, 30000 ); break;
      case 36: if( traitLevel( actor, ClassJob::Marauder ) >= 40 ) recast = 40000; break;
      case 37: if( traitLevel( actor, ClassJob::Marauder ) >= 48 ) duration( self, 85, 24000 ); break;
      case 38: if( traitLevel( actor, ClassJob::Marauder ) >= 36 ) duration( self, 86, 20000 ); break;
      case 39: if( traitLevel( actor, ClassJob::Marauder ) >= 32 ) duration( target, 2, 5000 ); break;
      case 40: if( traitLevel( actor, ClassJob::Marauder ) >= 44 ) modifier( self, ParamModifier::HPPercent, 20 ); break;
      case 55: if( traitLevel( actor, ClassJob::Pugilist ) >= 14 ) modifier( self, ParamModifier::Evasion, 20 ); break;
      case 57: if( traitLevel( actor, ClassJob::Pugilist ) >= 32 ) entry.curePotency = 650; break;
      case 59: if( traitLevel( actor, ClassJob::Pugilist ) >= 36 ) modifier( self, ParamModifier::CriticalHit, 30 ); break;
      case 61: if( traitLevel( actor, ClassJob::Pugilist ) >= 28 ) modifier( self, ParamModifier::DamageDealtPercent, 10 ); break;
      case 64: if( traitLevel( actor, ClassJob::Pugilist ) >= 44 ) recast = 40000; break;
      case 65: if( traitLevel( actor, ClassJob::Pugilist ) >= 48 ) modifier( target, ParamModifier::HealingMagicRecoveryPercent, 20 ); break;
      case 76: if( traitLevel( actor, ClassJob::Lancer ) >= 14 ) duration( target, 9, 20000 ); break;
      case 79: if( traitLevel( actor, ClassJob::Lancer ) >= 40 ) duration( self, 115, 24000 ); break;
      case 80: if( traitLevel( actor, ClassJob::Lancer ) >= 36 ) entry.restoreTP = 500; break;
      case 82: if( traitLevel( actor, ClassJob::Lancer ) >= 28 ) recast = 20000; break;
      case 83: if( traitLevel( actor, ClassJob::Lancer ) >= 32 ) recast = 50000; break;
      case 85:
        if( traitLevel( actor, ClassJob::Lancer ) >= 44 )
        {
          modifier( self, ParamModifier::DamageDealtPercent, 30 );
          modifier( self, ParamModifier::DamageTakenPercent, 15 );
        }
        break;
      case 87: if( traitLevel( actor, ClassJob::Lancer ) >= 48 ) duration( target, 121, 30000 ); break;
      case 101: if( traitLevel( actor, ClassJob::Archer ) >= 28 ) recast = 120000; break;
      case 157: modifier( self, ParamModifier::MagicBarrier, traitLevel( actor, ClassJob::Thaumaturge ) >= 48 ? 30 : 15 ); break;
      case 130: if( traitLevel( actor, ClassJob::Conjurer ) >= 48 ) modifier( self, ParamModifier::Refresh, 80 ); break;
      case 169:
        if( traitLevel( actor, ClassJob::Arcanist ) < 28 && target.size() == 2 && target.back().id == 183 )
          target.pop_back();
        break;
      case 175: if( traitLevel( actor, ClassJob::Arcanist ) >= 44 ) recast = 120000; break;
      case 176: if( traitLevel( actor, ClassJob::Arcanist ) >= 48 ) recast = 60000; break;
      case 2244: if( traitLevel( actor, ClassJob::Rogue ) >= 44 ) duration( target, 492, 30000 ); break;
      case 2249: if( traitLevel( actor, ClassJob::Rogue ) >= 28 ) modifier( target, ParamModifier::TpRefresh, 30 ); break;
      case 2254: entry.potency = traitLevel( actor, ClassJob::Rogue ) >= 48 ? 110 : 60; break;
      case 2869: if( traitLevel( actor, ClassJob::Machinist ) < 14 ) duration( target, 854, 18000 ); break;
      case 2876: if( traitLevel( actor, ClassJob::Machinist ) >= 28 ) recast = 60000; break;
      case 2879: if( traitLevel( actor, ClassJob::Machinist ) >= 32 ) recast = 15000; break;
      case 3590: case 3592: recast = 0; break; // Draw and Spread recharge on consumption.
      case 3606: if( traitLevel( actor, ClassJob::Astrologian ) >= 16 ) modifier( self, ParamModifier::MagicDamagePercent, -25 ); break;
      case 3607: if( traitLevel( actor, ClassJob::Astrologian ) >= 48 ) modifier( self, ParamModifier::Refresh, 80 ); break;
      case 3609: if( traitLevel( actor, ClassJob::Astrologian ) >= 44 ) modifier( target, ParamModifier::DamageDealtPercent, -10 ); break;
      case 3614: if( traitLevel( actor, ClassJob::Astrologian ) >= 28 ) recast = 40000; break;
      case 3618: if( traitLevel( actor, ClassJob::Darkknight ) >= 14 ) modifier( self, ParamModifier::DamageTakenPercent, -20 ); break;
      case 3620: if( traitLevel( actor, ClassJob::Darkknight ) < 32 ) duration( target, 741, 18000 ); break;
      case 3625: if( traitLevel( actor, ClassJob::Darkknight ) >= 20 ) recast = 40000; break;
      case 3626: if( traitLevel( actor, ClassJob::Darkknight ) >= 28 ) recast = 30000; break;
      case 3630: if( traitLevel( actor, ClassJob::Darkknight ) >= 44 ) modifier( self, ParamModifier::ParryPercent, 30 ); break;
    }
  }
}
