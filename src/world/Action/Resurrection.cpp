#include "Resurrection.h"
#include "AdditionalActions.h"
#include "FreeCompany/FcBonuses.h"

#include <Exd/ExdData.h>
#include <Network/CommonActorControl.h>
#include <Service.h>
#include <Util/Util.h>
#include <Util/UtilMath.h>

#include "Actor/Player.h"
#include "Encounter/Encounter.h"
#include "Network/Util/PacketUtil.h"
#include "StatusEffect/StatusEffect.h"
#include "xiv_offline/OfflineParty.h"

using namespace Sapphire;
using namespace Sapphire::Common;
using namespace Sapphire::World::Action;

uint16_t Resurrection::getSpell( Entity::Player& player, uint32_t requested )
{
  // Enhanced Raise and Enhanced Ascension remove the in-combat restriction.
  const auto level = player.getEffectiveLevel();
  uint16_t spell = 0;
  switch( player.getClass() )
  {
    case ClassJob::Conjurer:
    case ClassJob::Whitemage:
      if( player.isInCombat() && level < 28 )
        return 0;
      spell = Raise;
      break;
    case ClassJob::Astrologian:
      if( player.isInCombat() && level < 20 )
        return 0;
      spell = Ascend;
      break;
    case ClassJob::Arcanist:
    case ClassJob::Summoner:
    case ClassJob::Scholar:
      spell = Resurrect;
      break;
    default:
      break;
  }

  if( spell && ( !requested || requested == spell ) )
  {
    auto pAction = Service< Data::ExdData >::ref().getRow< Excel::Action >( spell );
    if( pAction && level >= pAction->data().Level )
      return spell;
  }

  // A borrowed Raise uses the learned action and active slot, never Enhanced Raise.
  if( ( !requested || requested == Raise ) && !player.isInCombat() && AdditionalActions::canUse( player, Raise ) )
    return Raise;
  return 0;
}

bool Resurrection::canTarget( Entity::Chara& source, Entity::Chara& target, uint32_t requested )
{
  if( !source.isPlayer() || !source.isAlive() || !target.isPlayer() || target.isAlive() ||
      target.getStatus() != ActorStatus::Dead || target.hasStatusEffect( PendingRaise ) ||
      target.getAsPlayer()->hasCondition( PlayerCondition::BetweenAreas ) ||
      source.getTerritoryId() != target.getTerritoryId() || source.getBoundEncounterId() != target.getBoundEncounterId() )
    return false;

  // In ARR a fall leaves the body below the platform until the pull ends.
  if( auto platform = Encounter::Encounter::activePlatform( target ); platform && platform->belowPlatform( target.getPos() ) )
    return false;

  const auto spell = getSpell( *source.getAsPlayer(), requested );
  if( !spell )
    return false;
  auto pAction = Service< Data::ExdData >::ref().getRow< Excel::Action >( spell );
  return pAction && Common::Util::distance( source.getPos(), target.getPos() ) <= pAction->data().SelectRange;
}

void Resurrection::offer( Entity::Chara& source, Entity::Chara& target, uint32_t spell )
{
  if( !canTarget( source, target, spell ) )
    return;

  target.addStatusEffectById( Sapphire::StatusEffect::make_StatusEffect(
          PendingRaise, source.getAsChara(), target.getAsChara(), 60000, 3000 ) );
  if( World::OfflineParty::isCompanion( target.getId() ) )
    accept( *target.getAsPlayer() );
}

bool Resurrection::limitRaise( Entity::Player& player )
{
  if( player.isAlive() || player.getStatus() != ActorStatus::Dead || player.hasCondition( PlayerCondition::BetweenAreas ) )
    return false;
  if( auto platform = Encounter::Encounter::activePlatform( player ); platform && platform->belowPlatform( player.getPos() ) )
    return false;
  player.removeStatusEffectById( { PendingRaise, Weakness, BrinkOfDeath } );
  player.setStatus( ActorStatus::Idle );
  player.setHp( player.getMaxHp() );
  player.setMp( player.getMaxMp() );
  const auto players = player.getInRangePlayerIds( true );
  Network::Util::Packet::sendActorControl( players, player.getId(), Network::ActorControl::SetStatus,
                                           static_cast< uint8_t >( ActorStatus::Idle ) );
  Network::Util::Packet::sendActorControl( players, player.getId(), Network::ActorControl::RaiseAnimation );
  Network::Util::Packet::sendHudParam( player );
  return true;
}

bool Resurrection::accept( Entity::Player& player )
{
  auto pOffer = player.getStatusEffectById( PendingRaise );
  if( !pOffer || player.isAlive() || player.getStatus() != ActorStatus::Dead ||
      player.hasCondition( PlayerCondition::BetweenAreas ) ||
      Common::Util::getTimeMs() >= pOffer->getStartTimeMs() + pOffer->getDuration() )
    return false;

  player.removeSingleStatusEffectById( PendingRaise );
  const auto penalty = player.hasStatusEffect( Weakness ) || player.hasStatusEffect( BrinkOfDeath ) ? BrinkOfDeath : Weakness;
  player.removeStatusEffectById( { Weakness, BrinkOfDeath } );
  player.setStatus( ActorStatus::Idle );
  player.setHp( std::max( 1u, player.getMaxHp() / 4 ) );
  player.setMp( player.getMaxMp() / 5 );
  player.setTp( 0 );
  const auto players = player.getInRangePlayerIds( true );
  Network::Util::Packet::sendActorControl( players, player.getId(), Network::ActorControl::SetStatus,
                                           static_cast< uint8_t >( ActorStatus::Idle ) );
  Network::Util::Packet::sendActorControl( players, player.getId(), Network::ActorControl::RaiseAnimation );
  const auto penaltyDuration = penalty == Weakness ? World::FcBonuses::reduce(
    100000u, Sapphire::World::FcBonuses::value( player, World::FcBonuses::WeaknessDuration ) ) : 100000u;
  player.addStatusEffectById( Sapphire::StatusEffect::make_StatusEffect(
          penalty, player.getAsChara(), player.getAsChara(), penaltyDuration, 3000 ) );
  Network::Util::Packet::sendHudParam( player );
  return true;
}
