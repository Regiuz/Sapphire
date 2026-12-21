#include "ActionResult.h"
#include "Resurrection.h"
#include <Exd/ExdData.h>
#include <xiv_offline/OfflineParty.h>
#include <cmath>
#include <Math/CalcStats.h>

#include <Service.h>
#include <Manager/PlayerMgr.h>
#include <Manager/StatusEffectMgr.h>
#include <Random/RNGMgr.h>

#include "Actor/Chara.h"
#include "Actor/CombatDamage.h"
#include "Actor/Player.h"
#include "StatusEffect/StatusEffect.h"

#include "Network/Util/PacketUtil.h"

#include "Script/ScriptMgr.h"

using namespace Sapphire;
using namespace Sapphire::Common;
using namespace Sapphire::World::Action;


ActionResult::ActionResult( Entity::CharaPtr source, Entity::CharaPtr target ) :
  m_target( std::move( target ) ), m_source( std::move( source ) )
{
  m_result.Arg0 = 0;
  m_result.Arg1 = 0;
  m_result.Arg2 = 0;
  m_result.Value = 0;
  m_result.Flag = static_cast< uint8_t >( ActionResultFlag::None );
  m_result.Type = CalcResultType::TypeNone;

  m_aggroModifier = 1;
}

Entity::CharaPtr ActionResult::getTarget() const
{
  return m_target;
}

void ActionResult::damage( uint32_t amount, CalcResultType hitType, uint8_t hitEffect, ActionResultFlag flag, float aggroModifier )
{
  const auto clamped = std::min< uint32_t >( amount, static_cast< uint32_t >( std::numeric_limits< int16_t >::max() ) );
  m_result.Arg0 = hitEffect;
  m_result.Value = static_cast< int16_t >( clamped );
  m_result.Flag = static_cast< uint8_t >( flag );
  m_result.Type = hitType;
  m_aggroModifier = aggroModifier;
}

void ActionResult::heal( uint32_t amount, CalcResultType hitType, uint8_t hitEffect, ActionResultFlag flag, float aggroModifier )
{
  const auto clamped = std::min< uint32_t >( amount, static_cast< uint32_t >( std::numeric_limits< int16_t >::max() ) );
  m_result.Arg0 = hitEffect;
  m_result.Value = static_cast< int16_t >( clamped );
  m_result.Flag = static_cast< uint8_t >( flag );
  m_result.Type = hitType;
  m_aggroModifier = aggroModifier;
}

void ActionResult::restoreMP( uint32_t amount, ActionResultFlag flag )
{
  const auto clamped = std::min< uint32_t >( amount, static_cast< uint32_t >( std::numeric_limits< int16_t >::max() ) );
  m_result.Value = static_cast< int16_t >( clamped );
  m_result.Flag = static_cast< uint8_t >( flag );
  m_result.Type = CalcResultType::TypeRecoverMp;
}

void ActionResult::startCombo( uint16_t actionId )
{
  m_result.Value = static_cast< int16_t >( actionId );
  m_result.Flag = static_cast< uint8_t >( ActionResultFlag::EffectOnSource );
  m_result.Type = CalcResultType::TypeCombo;
}

void ActionResult::knockback( uint32_t kbExdKey, float offset )
{
  m_result.Arg0 = offset;
  m_result.Value = kbExdKey;
  m_result.Type = CalcResultType::TypeKnockBack;
  // Resolve the direction with the damage snapshot. The caster can move
  // before the delayed impact task, particularly when Titan jumps.
  if( m_source && m_target )
  {
    const auto delta = m_target->getPos() - m_source->getPos();
    m_knockbackAngle = std::hypot( delta.x, delta.z ) > 0.001f ?
                       std::atan2( delta.x, delta.z ) : m_source->getRot();
  }
}

void ActionResult::comboSucceed()
{
  // no EffectOnSource flag on this
  m_result.Type = CalcResultType::TypeComboHit;
}

void ActionResult::applyStatusEffect( uint32_t id, int32_t duration, Entity::Chara& source, uint8_t param, bool applyAggro, bool shouldOverride )
{
  m_result.Value = static_cast< int16_t >( id );
  m_result.Arg2 = param;
  m_result.Type = CalcResultType::TypeSetStatus;

  m_bShouldOverride = shouldOverride;
  m_pStatus = Sapphire::StatusEffect::make_StatusEffect( id, source.getAsChara(), m_target, duration, 3000 );
  m_pStatus->setParam( param );

  m_applyStatusAggro = applyAggro;
}

void ActionResult::applyStatusEffect( uint32_t id, int32_t duration, Entity::Chara& source, uint8_t param, const std::vector< StatusModifier >& modifiers,
                                      uint32_t flag, bool statusToSource, bool applyAggro, bool shouldOverride, const World::Action::GroundAOE& groundAOE )
{
  m_result.Value = static_cast< int16_t >( id );
  m_result.Arg2 = param;
  m_result.Type = statusToSource ? CalcResultType::TypeSetStatusMe : CalcResultType::TypeSetStatus;
  if( statusToSource )
    m_result.Flag = static_cast< uint8_t >( ActionResultFlag::EffectOnSource );

  m_bShouldOverride = shouldOverride;
  m_pStatus = Sapphire::StatusEffect::make_StatusEffect( id, source.getAsChara(), m_target, duration, modifiers, groundAOE, flag, 3000 );
  m_pStatus->setParam( param );

  m_applyStatusAggro = applyAggro;
}

void ActionResult::applyStatusEffectSelf( uint32_t id, int32_t duration, uint8_t param, bool applyAggro, bool shouldOverride )
{
  m_result.Value = static_cast< int16_t >( id );
  m_result.Arg2 = param;
  m_result.Type = CalcResultType::TypeSetStatusMe;
  m_result.Flag = static_cast< uint8_t >( ActionResultFlag::EffectOnSource );

  m_bShouldOverride = shouldOverride;
  m_pStatus = Sapphire::StatusEffect::make_StatusEffect( id, m_target, m_target, duration, 3000 );
  m_pStatus->setParam( param );

  m_applyStatusAggro = applyAggro;
}

void ActionResult::applyStatusEffectSelf( uint32_t id, int32_t duration, uint8_t param, const std::vector< World::Action::StatusModifier >& modifiers,
                                          uint32_t flag, bool applyAggro, bool shouldOverride, const World::Action::GroundAOE& groundAOE )
{
  m_result.Value = static_cast< int16_t >( id );
  m_result.Arg2 = param;
  m_result.Type = CalcResultType::TypeSetStatusMe;
  m_result.Flag = static_cast< uint8_t >( Common::ActionResultFlag::EffectOnSource );

  m_bShouldOverride = shouldOverride;
  m_pStatus = Sapphire::StatusEffect::make_StatusEffect( id, m_target, m_target, duration, modifiers, groundAOE, flag, 3000 );
  m_pStatus->setParam( param );

  m_applyStatusAggro = applyAggro;
}

void ActionResult::replaceStatusEffect( Sapphire::StatusEffect::StatusEffectPtr& pOldStatus, uint32_t id, int32_t duration, Entity::Chara& source, uint8_t param,
                                        const std::vector< StatusModifier >& modifiers, uint32_t flag, bool statusToSource, bool applyAggro, const World::Action::GroundAOE& groundAOE )
{
  applyStatusEffect( id, duration, source, param, modifiers, flag, statusToSource, applyAggro, false, groundAOE );
  m_pOldStatus = std::move( pOldStatus );
  m_pStatus->setSlot( m_pOldStatus->getSlot() );
}

void ActionResult::replaceStatusEffectSelf( Sapphire::StatusEffect::StatusEffectPtr& pOldStatus, uint32_t id, int32_t duration, uint8_t param,
                                            const std::vector< World::Action::StatusModifier >& modifiers, uint32_t flag, bool applyAggro, const World::Action::GroundAOE& groundAOE )
{
  applyStatusEffectSelf( id, duration, param, modifiers, flag, applyAggro, false, groundAOE );
  m_pOldStatus = std::move( pOldStatus );
  m_pStatus->setSlot( m_pOldStatus->getSlot() );
}

void ActionResult::revive()
{
  m_result.Type = CalcResultType::TypeRevival;
}

void ActionResult::mount( uint16_t mountId )
{
  m_result.Value = static_cast< int16_t >( mountId );
  m_result.Arg0 = 1;
  m_result.Type = CalcResultType::TypeMount;
}

const Common::CalcResultParam& ActionResult::getCalcResultParam() const
{
  return m_result;
}

const Sapphire::StatusEffect::StatusEffectPtr ActionResult::getStatusEffect() const
{
  return m_pStatus;
}

void ActionResult::execute()
{
  const bool revival = m_result.Type == CalcResultType::TypeRevival;
  if( !m_target || ( !revival && !m_target->isAlive() ) ||
      ( m_source && !m_source->canResolveAction( *m_target, revival ) ) )
    return;

  switch( m_result.Type )
  {
    case CalcResultType::TypeKnockBack:
    {
      // The client moves its own actor from the effect packet and reports the
      // resulting position. Server-controlled players need a matching move.
      if( !m_source || !m_target->isPlayer() || !OfflineParty::isCompanion( m_target->getId() ) || !m_target->isAlive() )
        break;
      auto& exd = Service< Data::ExdData >::ref();
      // The packed Knockback struct targets a different sheet revision.
      auto& sheet = exd.getExdData()->get_category( "Knockback" ).get_data( xiv::exd::Language::en );
      const auto& rows = sheet.get_rows();
      const auto it = rows.find( m_result.Value );
      if( it == rows.end() || it->second.empty() )
        break;
      const auto distance = std::visit( []( auto value ) -> float {
        if constexpr( std::is_arithmetic_v< decltype( value ) > )
          return static_cast< float >( value );
        return 0.f;
      }, it->second.front() ) - m_result.Arg0;
      if( distance > 0.f )
      {
        auto pos = m_target->getPos();
        pos.x += std::sin( m_knockbackAngle ) * distance;
        pos.z += std::cos( m_knockbackAngle ) * distance;
        OfflineParty::displace( *m_target->getAsPlayer(), pos );
      }
      break;
    }

    case CalcResultType::TypeRevival:
    {
      if( m_source )
        Resurrection::offer( *m_source, *m_target );
      break;
    }

    case CalcResultType::TypeGuard:
    case CalcResultType::TypeParry:
    case CalcResultType::TypeDamageHp:
    case CalcResultType::TypeCriticalDamageHp:
    {
      auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();
      auto statusEffects( m_target->getStatusEffectMap() );
      for( auto& status : statusEffects )
      {
        scriptMgr.onPlayerHit( m_target, *status.second );
      }

      // Resolve barriers at impact. A cancelled action must not spend a shield.
      auto damage = static_cast< uint32_t >( m_result.Value );
      const bool magical = m_result.Arg0 == static_cast< uint8_t >( Common::ActionType::Magical );
      for( const auto& [ slot, pEffect ] : statusEffects )
      {
        if( !damage )
          break;
        const auto& modifiers = pEffect->getModifiers();
        auto it = modifiers.find( Common::ParamModifier::DamageBarrier );
        if( magical && it == modifiers.end() )
          it = modifiers.find( Common::ParamModifier::MagicBarrier );
        if( it == modifiers.end() || it->second <= 0 || m_target->getStatusEffectById( pEffect->getId() ) != pEffect )
          continue;

        const auto remaining = static_cast< uint32_t >( it->second );
        const auto absorbed = std::min( damage, remaining );
        damage -= absorbed;
        // Breaking a previous barrier can shift this effect to another slot.
        if( absorbed == remaining )
          m_target->removeStatusEffect( pEffect->getSlot() );
        else
          pEffect->setModifier( it->first, remaining - absorbed );
      }
      int32_t aggro = Sapphire::Math::CalcStats::calcAggro( *m_source, m_result.Value, m_aggroModifier );
      const auto hp = m_target->getHp();
      Entity::applyCombatDamage( *m_target, m_source, damage, aggro, false );
      // The integrity packet reports the original defender's HP. A return hit
      // changes the attacker's HP in the same packet group.
      if( m_result.Flag == static_cast< uint8_t >( ActionResultFlag::Reflected ) && m_target->getHp() < hp )
      {
        Network::Util::Packet::sendHudParam( *m_target );
        // Shock Spikes can stun on a damaging return hit. Never roll on a blocked or cancelled hit.
        if( m_target->isAlive() && m_source->hasStatusEffect( 199 ) && !m_target->hasStatusEffect( 2 ) &&
            Service< Common::Random::RNGMgr >::ref().getRandGenerator< int >( 1, 100 ).next() <= 10 )
        {
          constexpr auto flags = static_cast< uint32_t >( StatusEffectFlag::DebuffCategory ) |
                                 static_cast< uint32_t >( StatusEffectFlag::LockActions ) |
                                 static_cast< uint32_t >( StatusEffectFlag::LockControl ) |
                                 static_cast< uint32_t >( StatusEffectFlag::LockMovement ) |
                                 static_cast< uint32_t >( StatusEffectFlag::RemoveOnDeath );
          Service< World::Manager::StatusEffectMgr >::ref().applyStatusEffect( m_source, m_target, 2, 2000, 0, {}, flags, false );
        }
      }
      if( m_target->getHp() < hp && m_target->hasStatusEffect( 3 ) )
        m_target->removeSingleStatusEffectById( 3 );
      break;
    }

    case CalcResultType::TypeRecoverHp:
    case CalcResultType::TypeCriticalRecoverHp:
    {
      m_target->heal( m_result.Value, false );

      if( m_aggroModifier != 0 )
      {
        int32_t aggro = Sapphire::Math::CalcStats::calcAggro( *m_source, m_result.Value, m_aggroModifier );
        Entity::applyHealingEnmity( m_source, m_target, aggro );
      }
      break;
    }

    case CalcResultType::TypeRecoverMp:
    {
      m_target->restoreMP( m_result.Value );
      break;
    }

    case CalcResultType::TypeSetStatus:
    case CalcResultType::TypeSetStatusMe:
    {
      // Several Seedlings can strike before the first integrity task runs.
      // Resolve Burrs against the live stack, including hits from other casters.
      if( m_result.Value == 303 && m_source->isBattleNpc() )
      {
        if( !m_target->isAlive() )
          break;
        auto old = m_target->getStatusEffectById( 303 );
        const auto stacks = std::min< uint16_t >( 9, old ? old->getParam() + 1 : 1 );
        m_pStatus->setParam( stacks );
        if( old )
          m_target->replaceSingleStatusEffect( old->getSlot(), m_pStatus );
        else
          m_target->addStatusEffectById( m_pStatus );
        const auto tick = m_pStatus->getTickEffect();
        if( tick.first == Common::ParamModifier::TickDamage )
          m_pStatus->registerTickEffect( tick.first, tick.second * stacks );
        break;
      }
      if( m_bShouldOverride )
      {
        for( auto const& entry : m_target->getStatusEffectMap() )
        {
          auto statusEffect = entry.second;
          if( statusEffect->getId() == m_result.Value && statusEffect->getSrcActorId() == m_pStatus->getSrcActorId() )
          {
            statusEffect->refresh( m_pStatus->getDuration() );
            m_pStatus = statusEffect;

            Network::Util::Packet::sendHudParam( *m_target );

            if( m_applyStatusAggro )
            {
              auto aggro = Sapphire::Math::CalcStats::calcStatusAggro( *m_source );
              if( m_pStatus->getFlag() & static_cast< uint8_t >( StatusEffectFlag::BuffCategory ) )
              {
                splitAggroApplication( aggro );
              }
              else if( m_pStatus->getFlag() & static_cast< uint8_t >( StatusEffectFlag::DebuffCategory ) )
              {
                m_target->onActionHostile( m_source, aggro );
              }
            }
            return;
          }
        }
      }

      // The slot captured at cast time may now hold an entirely different effect.
      if( m_pOldStatus && m_target->getStatusEffectById( m_pOldStatus->getId() ) == m_pOldStatus )
        m_target->replaceSingleStatusEffect( m_pOldStatus->getSlot(), m_pStatus );
      else if( !m_bShouldOverride )
        m_target->addStatusEffectByIdIfNotExist( m_pStatus );
      else
        m_target->addStatusEffectById( m_pStatus );

      if( m_applyStatusAggro )
      {
        auto aggro = Sapphire::Math::CalcStats::calcStatusAggro( *m_source );
        if( m_pStatus->getFlag() & static_cast< uint8_t >( StatusEffectFlag::BuffCategory ) )
        {
          splitAggroApplication( aggro );
        }
        else if( m_pStatus->getFlag() & static_cast< uint8_t >( StatusEffectFlag::DebuffCategory ) )
        {
          m_target->onActionHostile( m_source, aggro );
        }
      }
      break;
    }

    case CalcResultType::TypeMount:
    {
      auto pPlayer = m_target->getAsPlayer();
      pPlayer->setMount( m_result.Value );
      break;
    }

    default:
      break;
  }
}

void ActionResult::splitAggroApplication( float aggro )
{
  auto hateList = m_target->getHateList();
  // avoid division by 0
  if( hateList.empty() )
    return;

  aggro = aggro / hateList.size();
  for( auto entry : hateList )
  {
    if( entry && entry->isAlive() )
    {
      entry->onActionHostile( m_source, aggro );
    }
  }
}
