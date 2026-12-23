#pragma once

#include "Traits.h"
#include "THM/AstralUmbral.h"
#include <Action/ActionResultBuilder.h>
#include <Actor/Player.h>
#include <Random/RNGMgr.h>
#include <StatusEffect/StatusEffect.h>

namespace Sapphire::World::Action::BlackMagic
{
  using Common::ClassJob;
  constexpr uint32_t buff = static_cast< uint32_t >( Common::StatusEffectFlag::BuffCategory ) |
                            static_cast< uint32_t >( Common::StatusEffectFlag::RemoveOnDeath );
  constexpr uint16_t Firestarter = 165, Thundercloud = 164, Sharpcast = 867, Enochian = 868;

  inline bool thunder( uint32_t id ) { return id == 144 || id == 148 || id == 153; }

  inline bool freeCast( const Entity::Chara& caster, uint32_t id )
  {
    return ( id == 152 && caster.getStatusEffectById( Firestarter ) ) ||
           ( thunder( id ) && caster.getStatusEffectById( Thundercloud ) );
  }

  inline bool canCast( Entity::Player& caster, uint32_t id )
  {
    auto source = caster.getAsChara();
    switch( id )
    {
      case 149: return THM::getAstralFire( source ) || THM::getUmbralIce( source );
      case 3576: return caster.hasStatusEffect( Enochian ) && THM::getUmbralIce( source );
      case 3577: return caster.hasStatusEffect( Enochian ) && THM::getAstralFire( source );
      default: return true;
    }
  }

  // Only a successful hit can spend the proc. Sharpcast can replace a
  // Thundercloud consumed by this same cast.
  inline void onHit( Entity::Player& caster, uint32_t id, ActionEntry& entry, ActionResultBuilder& results, bool procCast )
  {
    if( id == 152 && procCast )
      caster.removeSingleStatusEffectById( Firestarter );
    if( id != 156 && id != 141 && !thunder( id ) )
      return;

    const auto level = traitLevel( caster, ClassJob::Thaumaturge );
    const bool sharp = caster.hasStatusEffect( Sharpcast );
    if( sharp ) caster.removeSingleStatusEffectById( Sharpcast );
    const auto roll = [sharp]( int percent ) {
      return sharp || Common::Service< Common::Random::RNGMgr >::ref().getRandGenerator< int >( 1, 100 ).next() <= percent;
    };
    if( id == 156 )
    {
      if( level >= 24 && roll( 20 ) ) entry.potency *= 2;
    }
    else if( id == 141 )
    {
      if( level >= 44 && roll( 40 ) )
        results.applyStatusEffectSelf( Firestarter, 12000, 0, {}, buff, true );
    }
    else
    {
      if( procCast && caster.hasStatusEffect( Thundercloud ) )
      {
        entry.potency += 40 * ( id == 144 ? 6 : id == 148 ? 7 : 8 );
        caster.removeSingleStatusEffectById( Thundercloud );
      }
      if( sharp && level >= 28 )
        results.applyStatusEffectSelf( Thundercloud, 12000, 0, {}, buff, true );
    }
  }

  // Resolve once per cast, after calculating damage in the old element.
  inline void transition( Entity::CharaPtr& source, uint32_t id, ActionResultBuilderPtr& results )
  {
    switch( id )
    {
      case 146: case 159: THM::applyUmbralIce( source, results ); break;
      case 147: THM::applyAstralFire( source, results ); break;
      case 152: case 162: THM::setAstralFire( source, results, 3 ); break;
      case 154: THM::setUmbralIce( source, results, 3 ); break;
      case 3576:
        if( auto current = source->getStatusEffectById( Enochian ) )
        {
          const auto duration = current->getDuration();
          if( duration > 5000 )
            results->replaceStatusEffectSelf( current, Enochian, duration - 5000, 0,
              { { Common::ParamModifier::MagicDamagePercent, 5 } }, buff );
          else
            source->removeSingleStatusEffectById( Enochian );
        }
        break;
    }
  }
}
