#include "ActionResultBuilder.h"
#include <algorithm>
#include <Random/RNGMgr.h>
#include "ActionResult.h"

#include <Actor/Player.h>
#include <Inventory/Item.h>
#include <Actor/BNpc.h>
#include <Math/CalcStats.h>

#include <Network/PacketWrappers/EffectPacket.h>
#include <Network/PacketWrappers/EffectPacket1.h>

#include <Territory/Territory.h>

#include <Util/Util.h>
#include <Util/UtilMath.h>
#include <Exd/ExdData.h>

#include <Logging/Logger.h>
#include <Manager/TerritoryMgr.h>
#include <Manager/MgrUtil.h>
#include <Service.h>

#include <Manager/TaskMgr.h>
#include <Task/ActionIntegrityTask.h>
#include "NpcTiming.h"

using namespace Sapphire;
using namespace Sapphire::World::Action;
using namespace Sapphire::World::Manager;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets::Server;

ActionResultBuilder::ActionResultBuilder( Entity::CharaPtr source, uint32_t actionId, float aggroModifier, uint32_t resultId, uint16_t requestId ) :
  m_sourceChara( std::move( source ) ),
  m_actionId( actionId ),
  m_aggroModifier( aggroModifier ),
  m_resultId( resultId ),
  m_requestId( requestId )
{

}

void ActionResultBuilder::addResultToActor( Entity::CharaPtr& chara, ActionResultPtr result )
{
  auto it = m_actorResultsMap.find( chara );
  if( it == m_actorResultsMap.end() )
  {
    m_actorResultsMap[ chara ].push_back( std::move( result ) );
    return;
  }

  it->second.push_back( std::move( result ) );
}

void ActionResultBuilder::heal( Entity::CharaPtr& effectTarget, Entity::CharaPtr& healingTarget, uint32_t amount, Common::CalcResultType hitType, Common::ActionResultFlag flag )
{
  float aggro = m_aggroModifier;
  if( !m_applyHealAggro )
    aggro = 0;

  m_applyStatusAggro = false; // Status effects only apply aggro if there is no damage or heal from the action itself
  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, healingTarget );
  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto actionData = exdData.getRow< Excel::Action >( m_actionId );
  if( static_cast< Common::ActionCategory >( actionData->data().Category ) == Common::ActionCategory::Spell )
  {
    const auto recovery = healingTarget->getModifier( Common::ParamModifier::HealingMagicRecoveryPercent );
    amount = static_cast< uint32_t >( amount * std::max( 0.f, recovery ) );
  }
  nextResult->heal( amount, hitType, std::abs( actionData->data().AttackType ), flag, aggro );
  addResultToActor( effectTarget, nextResult );
}

void ActionResultBuilder::restoreMP( Entity::CharaPtr& target, Entity::CharaPtr& restoringTarget, uint32_t amount, Common::ActionResultFlag flag )
{
  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, restoringTarget );// restore mp source actor
  nextResult->restoreMP( amount, flag );
  addResultToActor( target, nextResult );
}

namespace
{
  bool triggersSpikes( Entity::Player& attacker, Entity::Chara& defender, uint32_t id, int range, uint8_t attackType )
  {
    constexpr uint16_t BlazeSpikes = 197, IceSpikes = 198, ShockSpikes = 199;
    if( !defender.isBattleNpc() || ( !defender.hasStatusEffect( IceSpikes ) && !defender.hasStatusEffect( BlazeSpikes ) &&
                                     !defender.hasStatusEffect( ShockSpikes ) ) ||
        defender.getInvincibilityType() == Common::InvincibilityIgnoreDamage )
      return false;
    // Weapon attacks can inherit their range from the equipped weapon.
    if( id == 8 || range > 3 || ( id != 7 &&
        ( attackType < static_cast< uint8_t >( Common::ActionType::Slashing ) ||
          attackType > static_cast< uint8_t >( Common::ActionType::Blunt ) ) ) )
      return false;
    auto weapon = attacker.getEquippedWeapon();
    if( weapon && ( weapon->getCategory() == Common::ItemUICategory::ArchersArm ||
                    weapon->getCategory() == Common::ItemUICategory::MachinistsArm ) )
      return false;
    return Common::Util::distance( attacker.getPos(), defender.getPos() ) <=
           3.f + attacker.getRadius() + defender.getRadius();
  }
}

void ActionResultBuilder::fixedDamage( Entity::CharaPtr& target, uint32_t amount )
{
  auto result = make_ActionResult( m_sourceChara, target );
  result->damage( amount, Common::TypeDamageHp, 0, Common::ActionResultFlag::None, m_aggroModifier );
  addResultToActor( target, result );
}

void ActionResultBuilder::damage( Entity::CharaPtr& effectTarget, Entity::CharaPtr& damagingTarget, uint32_t amount, Common::CalcResultType hitType, Common::ActionResultFlag flag )
{
  m_applyHealAggro = false; // Heal as a secondary effect does not apply aggro
  m_applyStatusAggro = false; // Status effects only apply aggro if there is no damage or heal from the action itself
  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, damagingTarget );
  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto actionData = exdData.getRow< Excel::Action >( m_actionId );
  const auto attackType = static_cast< uint8_t >( std::abs( actionData->data().AttackType ) );
  if( m_sourceChara->isBattleNpc() && damagingTarget->isPlayer() )
  {
    auto pTarget = damagingTarget->getAsPlayer();
    amount = Math::CalcStats::calcBNpcDamageTaken( *m_sourceChara, *pTarget, amount, attackType );
    if( hitType == Common::TypeDamageHp && attackType >= static_cast< uint8_t >( Common::ActionType::Slashing ) &&
        attackType <= static_cast< uint8_t >( Common::ActionType::Blunt ) )
    {
      auto roll = Common::Service< Common::Random::RNGMgr >::ref().getRandGenerator< float >( 0, 100 );
      const float block = roll.next();
      hitType = Math::CalcStats::resolvePhysicalHit( *m_sourceChara, *pTarget, amount, block, roll.next() );
    }
  }
  else if( damagingTarget->isBattleNpc() )
    amount = static_cast< uint32_t >( amount * std::max( 0.f, damagingTarget->getModifier( Common::ParamModifier::DamageTakenPercent ) ) );
  nextResult->damage( amount, hitType, attackType, flag, m_aggroModifier );
  addResultToActor( damagingTarget, nextResult );

  // Resolve contact once with the direct hit. Building the return hit
  // explicitly keeps it out of the attack and periodic damage pipelines.
  if( amount && ( hitType == Common::TypeDamageHp || hitType == Common::TypeCriticalDamageHp ) &&
      m_sourceChara->isPlayer() &&
      triggersSpikes( *m_sourceChara->getAsPlayer(), *damagingTarget, m_actionId, actionData->data().SelectRange, attackType ) )
  {
    auto attacker = m_sourceChara->getAsPlayer();
    const auto magic = static_cast< uint8_t >( Common::ActionType::Magical );
    const auto raw = 3u + damagingTarget->getEffectiveLevel() / 2;
    const auto spikes = Math::CalcStats::calcBNpcDamageTaken( *damagingTarget, *attacker, raw, magic );
    auto counter = make_ActionResult( damagingTarget, m_sourceChara );
    counter->damage( spikes, Common::TypeDamageHp, magic, Common::ActionResultFlag::Reflected, 1.f );
    addResultToActor( damagingTarget, counter );
  }

  // Drain Touch pairs the post-mitigation hit and recovery in one result.
  if( m_actionId == 988 && amount )
    heal( damagingTarget, m_sourceChara, std::min( amount, damagingTarget->getHp() ) / 4,
          Common::TypeRecoverHp, Common::ActionResultFlag::EffectOnSource );

  // Elemental weapon buffs add one separate magic hit. A block on the
  // weapon swing does not block the bonus. Preserve the encounter value
  // for Enthunder and scale ordinary enemies' buffs with their level.
  constexpr uint16_t Enfire = 204, Enaero = 206, Enthunder = 208;
  auto npc = m_sourceChara->getAsBNpc();
  if( npc && m_actionId == npc->getAutoAttackId() && damagingTarget->isPlayer() &&
      ( npc->hasStatusEffect( Enthunder ) || npc->hasStatusEffect( Enfire ) || npc->hasStatusEffect( Enaero ) ) )
  {
    const auto magic = static_cast< uint8_t >( Common::ActionType::Magical );
    const auto raw = npc->hasStatusEffect( Enthunder ) ? 25u : 3u + npc->getEffectiveLevel() / 3;
    const auto bonus = Math::CalcStats::calcBNpcDamageTaken( *npc, *damagingTarget->getAsPlayer(), raw, magic );
    auto elemental = make_ActionResult( m_sourceChara, damagingTarget );
    elemental->damage( bonus, Common::TypeDamageHp, magic, flag, m_aggroModifier );
    addResultToActor( damagingTarget, elemental );
  }
}

void ActionResultBuilder::startCombo( Entity::CharaPtr& target, uint16_t actionId )
{
  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, target );
  nextResult->startCombo( actionId );
  addResultToActor( target, nextResult );
}

void ActionResultBuilder::knockback( Entity::CharaPtr& target, uint32_t kbExdKey, float offset )
{
  if( auto npc = target->getAsBNpc(); npc && npc->hasFlag( Entity::PassiveObject ) )
    return;

  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, target );
  nextResult->knockback( kbExdKey, offset );
  addResultToActor( target, nextResult );
}

void ActionResultBuilder::comboSucceed( Entity::CharaPtr& target )
{
  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, target );
  nextResult->comboSucceed();
  addResultToActor( target, nextResult );
}

void ActionResultBuilder::applyStatusEffect( Entity::CharaPtr& target, uint16_t statusId, uint32_t duration, uint8_t param, bool shouldOverride )
{
  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, target );
  nextResult->applyStatusEffect( statusId, duration, *m_sourceChara, param, m_applyStatusAggro, shouldOverride );
  addResultToActor( target, nextResult );
}

void ActionResultBuilder::applyStatusEffect( Entity::CharaPtr& target, uint16_t statusId, uint32_t duration, uint8_t param, const std::vector< World::Action::StatusModifier >& modifiers,
                                             uint32_t flag, bool statusToSource, bool shouldOverride, const World::Action::GroundAOE& groundAOE )
{
  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, target );
  nextResult->applyStatusEffect( statusId, duration, *m_sourceChara, param, modifiers, flag, statusToSource, m_applyStatusAggro, shouldOverride, groundAOE );
  addResultToActor( target, nextResult );
}

void ActionResultBuilder::applyStatusEffectSelf( uint16_t statusId, uint32_t duration, uint8_t param, bool shouldOverride )
{
  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, m_sourceChara );
  nextResult->applyStatusEffectSelf( statusId, duration, param, m_applyStatusAggro, shouldOverride );
  addResultToActor( m_sourceChara, nextResult );
}

void ActionResultBuilder::applyStatusEffectSelf( uint16_t statusId, uint32_t duration, uint8_t param, const std::vector< World::Action::StatusModifier >& modifiers,
                                                 uint32_t flag, bool shouldOverride, const World::Action::GroundAOE& groundAOE )
{
  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, m_sourceChara );
  nextResult->applyStatusEffectSelf( statusId, duration, param, modifiers, flag, m_applyStatusAggro, shouldOverride, groundAOE );
  addResultToActor( m_sourceChara, nextResult );
}

void ActionResultBuilder::replaceStatusEffect( Sapphire::StatusEffect::StatusEffectPtr& pOldStatus, Entity::CharaPtr& target, uint16_t statusId, uint32_t duration, uint8_t param,
                                               const std::vector< World::Action::StatusModifier >& modifiers, uint32_t flag, bool statusToSource, const World::Action::GroundAOE& groundAOE )
{
  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, target );
  nextResult->replaceStatusEffect( pOldStatus, statusId, duration, *m_sourceChara, param, modifiers, flag, statusToSource, m_applyStatusAggro, groundAOE );
  addResultToActor( target, nextResult );
}

void ActionResultBuilder::replaceStatusEffectSelf( Sapphire::StatusEffect::StatusEffectPtr& pOldStatus, uint16_t statusId, uint32_t duration, uint8_t param,
                                                   const std::vector< World::Action::StatusModifier >& modifiers, uint32_t flag, const World::Action::GroundAOE& groundAOE )
{
  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, m_sourceChara );
  nextResult->replaceStatusEffectSelf( pOldStatus, statusId, duration, param, modifiers, flag, m_applyStatusAggro, groundAOE );
  addResultToActor( m_sourceChara, nextResult );
}

void ActionResultBuilder::revive( Entity::CharaPtr& target )
{
  auto pResult = make_ActionResult( m_sourceChara, target );
  pResult->revive();
  addResultToActor( target, pResult );
}

void ActionResultBuilder::mount( Entity::CharaPtr& target, uint16_t mountId )
{
  ActionResultPtr nextResult = make_ActionResult( m_sourceChara, target );
  nextResult->mount( mountId );
  addResultToActor( target, nextResult );
}

void ActionResultBuilder::sendActionResults( const std::vector< Entity::CharaPtr >& targetList )
{
  auto inRange = m_sourceChara->getInRangePlayerIds( true );

  // Send once even on a miss. Each packet consumes only the actors it serializes.
  do
  {
    auto packet = createActionResultPacket( targetList );
    server().queueForPlayers( inRange, packet );
  } while( !m_actorResultsMap.empty() );
}

std::shared_ptr< FFXIVPacketBase > ActionResultBuilder::createActionResultPacket( const std::vector< Entity::CharaPtr >& targetList )
{
  auto targetCount = targetList.size();
  auto& taskMgr = Common::Service< World::Manager::TaskMgr >::ref();
  const auto delay = integrityDelayMs( m_sourceChara->isBattleNpc(), m_actionId );

  // need to get actionData
  auto& exdData = Common::Service< Data::ExdData >::ref();

  auto actionData = exdData.getRow< Excel::Action >( m_actionId );
  if( !actionData )
    throw std::runtime_error( "No actiondata found!" );

  if( targetCount > 1 || actionData->data().EffectType != static_cast< uint8_t >( Common::CastType::SingleTarget ) ) // use AoeEffect packets
  {
    // Self-centred attacks name the caster even when everyone dodges.
    const auto mainTarget = m_mainTarget.value_or( targetList.empty() ? Common::INVALID_GAME_OBJECT_ID : targetList.front()->getId() );
    auto actionResult = makeEffectPacket( m_castActorId.value_or( m_sourceChara->getId() ), mainTarget, m_actionId );
    actionResult->setRotation( m_castPosition ? m_castRotation : m_sourceChara->getRotUInt16() );
    actionResult->setRequestId( m_requestId );
    actionResult->setResultId( m_resultId );
    auto pos = m_castPosition.value_or( m_sourceChara->getPos() );
    actionResult->setTargetPosition( pos );


    const bool hitsCaster = std::find( targetList.begin(), targetList.end(), m_sourceChara ) != targetList.end();
    for( auto it = m_actorResultsMap.begin(); it != m_actorResultsMap.end() && actionResult->data().TargetCount < 16; )
    {
      auto& [ actor, actorResultList ] = *it;
      if( actor )
        taskMgr.queueTask( World::makeActionIntegrityTask( m_resultId, m_sourceChara, actor, actorResultList, delay ) );

      for( auto& result : actorResultList )
      {
        const auto target = actor == m_sourceChara && !hitsCaster && !targetList.empty() ? targetList.front() : actor;
        if( target )
          actionResult->addEffect( target->getId(), result->getCalcResultParam(), result->getTarget() == m_sourceChara );
      }
      it = m_actorResultsMap.erase( it );
    }
    return actionResult;
  }
  else  // use Effect for single target
  {
    uint32_t mainTargetId = targetList.empty() ? m_sourceChara->getId() : targetList[ 0 ]->getId();
    auto actionResult = makeEffectPacket1( m_castActorId.value_or( m_sourceChara->getId() ), mainTargetId, m_actionId );
    if( m_itemKey )
      actionResult->setItemKey( m_itemKey );
    actionResult->setRotation( m_castPosition ? m_castRotation : m_sourceChara->getRotUInt16() );
    actionResult->setRequestId( m_requestId );
    actionResult->setResultId( m_resultId );

    for( auto& [ actor, actorResultList ] : m_actorResultsMap )
    {
      if( actor )
        taskMgr.queueTask( World::makeActionIntegrityTask( m_resultId, m_sourceChara, actor, actorResultList, delay ) );

      for( auto& result : actorResultList )
      {
        const auto& effect = result->getCalcResultParam();
        if( result->getTarget() == m_sourceChara &&
            result->getCalcResultParam().Type != Common::CalcResultType::TypeSetStatusMe )
          actionResult->addSourceEffect( effect );
        else
          actionResult->addTargetEffect( effect );
      }
    }

    m_actorResultsMap.clear();
    return actionResult;
  }
}
