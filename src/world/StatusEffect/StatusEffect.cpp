#include <Exd/ExdData.h>
#include <Util/Util.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <Logging/Logger.h>

#include <algorithm>
#include <Service.h>

#include "Action/ActionLut.h"
#include "Actor/Chara.h"
#include "Actor/BNpc.h"
#include "Actor/Player.h"
#include "Actor/GameObject.h"
#include "Common.h"
#include "Manager/PlayerMgr.h"
#include "Manager/StatusEffectMgr.h"
#include <Manager/TerritoryMgr.h>
#include <Territory/Territory.h>
#include <Navi/NaviProvider.h>

#include "Inventory/Item.h"

#include <Math/CalcStats.h>
#include "Util/UtilMath.h"

#include "Script/ScriptMgr.h"

#include "StatusEffect.h"
#include "WorldServer.h"
#include <Action/Job/Ninja.h>
#include <Action/Job/Astrologian.h>

#include <AI/TargetHelper.h>

using namespace Sapphire;
using namespace Sapphire::Common;
using namespace Sapphire::Network::Packets;

Sapphire::StatusEffect::StatusEffect::StatusEffect( uint32_t id, Entity::CharaPtr sourceActor, Entity::CharaPtr targetActor,
                                                    uint32_t duration, const std::vector< World::Action::StatusModifier >& modifiers, uint32_t flag, uint32_t tickRate ) :
  StatusEffect( id, sourceActor, targetActor, duration, tickRate )
{
  m_statusModifiers = modifiers;
  m_flag = flag;
}

Sapphire::StatusEffect::StatusEffect::StatusEffect( uint32_t id, Entity::CharaPtr sourceActor, Entity::CharaPtr targetActor,
                                                    uint32_t duration, const std::vector< World::Action::StatusModifier >& modifiers, const World::Action::GroundAOE& groundAOE,
                                                    uint32_t flag, uint32_t tickRate ) :
  StatusEffect( id, sourceActor, targetActor, duration, tickRate )
{
  m_statusModifiers = modifiers;
  m_groundAOE = groundAOE;
  m_flag = flag;
}

Sapphire::StatusEffect::StatusEffect::StatusEffect( uint32_t id, Entity::CharaPtr sourceActor, Entity::CharaPtr targetActor,
                                                    uint32_t duration, uint32_t tickRate ) :
  m_id( id ),
  m_sourceActor( sourceActor ),
  m_targetActor( targetActor ),
  m_duration( duration ),
  m_modifiers( {} ),
  m_startTime( 0 ),
  m_tickRate( tickRate ),
  m_lastTick( 0 ),
  m_flag( 0 )
{
  auto& exdData = Common::Service< Data::ExdData >::ref();
  auto entry = exdData.getRow< Excel::Status >( id );
  m_name = entry->getString( entry->data().Text.Name );

  std::replace( m_name.begin(), m_name.end(), ' ', '_' );
  std::replace( m_name.begin(), m_name.end(), ':', '_' );
  std::replace( m_name.begin(), m_name.end(), '&', '_' );
  std::replace( m_name.begin(), m_name.end(), '+', 'p' );
  Util::eraseAll( m_name, '\'' );
  Util::eraseAll( m_name, '&' );
  Util::eraseAll( m_name, '-' );
  Util::eraseAll( m_name, '(' );
  Util::eraseAll( m_name, ')' );

  m_flag |= entry->data().Category;
  if( entry->data().Forever )
    m_flag |= static_cast< uint32_t >( Common::StatusEffectFlag::Permanent );
  if( entry->data().CanOff )
    m_flag |= static_cast< uint32_t >( Common::StatusEffectFlag::CanStatusOff );
  if( entry->data().NotAction )
    m_flag |= static_cast< uint32_t >( Common::StatusEffectFlag::LockActions );
  if( entry->data().NotControl )
    m_flag |= static_cast< uint32_t >( Common::StatusEffectFlag::LockControl );
  if( entry->data().NotMove )
    m_flag |= static_cast< uint32_t >( Common::StatusEffectFlag::LockMovement );
  if( entry->data().NotLookAt )
    m_flag |= static_cast< uint32_t >( Common::StatusEffectFlag::IsGaze );
  if( entry->data().FcAction )
    m_flag |= static_cast< uint32_t >( Common::StatusEffectFlag::FcBuff );
}


Sapphire::StatusEffect::StatusEffect::~StatusEffect()
{
}

void Sapphire::StatusEffect::StatusEffect::registerTickEffect( ParamModifier type, uint32_t param )
{
  m_currTickEffect = std::make_pair( type, param );
}

std::pair< ParamModifier, uint32_t > Sapphire::StatusEffect::StatusEffect::getTickEffect()
{
  return m_currTickEffect;
}

void Sapphire::StatusEffect::StatusEffect::onTick()
{
  m_lastTick = Util::getTimeMs();
  if( m_id == 751 && m_targetActor->isAlive() )
  {
    const auto cost = std::max( 1u, m_targetActor->getMaxMp() * 3 / 100 );
    if( m_targetActor->getMp() <= cost )
    {
      m_targetActor->setMp( 0 );
      m_targetActor->removeSingleStatusEffectById( 751 );
    }
    else m_targetActor->setMp( m_targetActor->getMp() - cost );
    return;
  }
  if( m_id == 848 && m_targetActor->isPlayer() && m_targetActor->isAlive() )
    return World::Action::Astrologian::pulse( *m_targetActor->getAsPlayer() );
  if( ( m_id == 495 || m_id == 834 ) && m_targetActor->isAlive() )
  {
    const auto refresh = m_modifiers.find( Common::ParamModifier::TpRefresh );
    if( refresh != m_modifiers.end() )
      m_targetActor->setTp( std::min( 1000, m_targetActor->getTp() + refresh->second ) );
    return;
  }
  if( m_id == 184 && m_targetActor->isBattleNpc() && m_targetActor->isAlive() )
  {
    auto npc = m_targetActor->getAsBNpc();
    if( auto owner = npc->getBuddyOwner(); owner && owner == m_sourceActor && owner->summon().actorId() == npc->getId() )
      Common::Service< World::Manager::StatusEffectMgr >::ref().heal( owner, npc, npc->getMaxHp() * 8 / 100 );
    return;
  }

  auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();
  bool hasScript = scriptMgr.onStatusTick( m_targetActor, *this );

  if( !hasScript && m_currTickEffect.second )
  {
    auto& statusEffectMgr = Common::Service< World::Manager::StatusEffectMgr >::ref();
    statusEffectMgr.applyTick( m_sourceActor, m_targetActor, m_currTickEffect.first, m_currTickEffect.second );
    return;
  }

  if( !hasScript && getFlag() & static_cast< uint32_t >( Common::StatusEffectFlag::GroundTarget ) && m_groundAOE.vfxId > 0 )
  {
    // filter by allies
    auto pPartyFilter = std::make_shared< World::AI::PartyMemberFilter >();
    auto pBattalionFilter = std::make_shared< World::AI::OwnBattalionFilter >();
    auto pDeadFilter = std::make_shared< World::AI::IsDeadFilter >();
    auto pEncounterFilter = std::make_shared< World::AI::SameEncounterFilter >();

    if( m_targetActor->getAreaObject() == nullptr )
      return;

    if( m_groundAOE.actionId == 3573 ) return; // Ley Lines uses position updates rather than damage ticks.
    if( auto pAreaObject = m_targetActor->getAreaObject(); pAreaObject->getActionId() == m_groundAOE.actionId )
    {
      auto& statusEffectMgr = Common::Service< World::Manager::StatusEffectMgr >::ref();
      auto inRange = m_groundAOE.actionId == 188 ? m_targetActor->getActionTargets( true ) :
                                                  m_targetActor->getInRangeActors( true );

      // todo: probably use selectors
      for( auto& pActor : inRange )
      {
        if( !pActor->isChara() )
          continue;

        auto pChara = pActor->getAsChara();

        // dont hit dead targets
        // todo: are there puddles which revive actors?
        if( pDeadFilter->isApplicable( m_sourceActor, pChara ) || !pEncounterFilter->isApplicable( m_sourceActor, pChara ) )
          continue;
        
        const auto& pos = pAreaObject->getPos();
        const auto& potency = pAreaObject->getActionPotency();
        if( Common::Util::distance( pos, pChara->getPos() ) <= m_groundAOE.radius + pChara->getRadius() )
        {
          if( m_groundAOE.actionId == 791 )
          {
            auto pet = m_sourceActor->getAsBNpc();
            auto owner = pet ? pet->getBuddyOwner() : nullptr;
            auto enemy = pChara->getAsBNpc();
            if( owner && enemy && owner->isHostile( *enemy ) && owner->hateListHasEntry( *enemy ) &&
                !enemy->hasFlag( Entity::Invisible | Entity::Untargetable ) )
              statusEffectMgr.applyTick( pet, enemy, Common::ParamModifier::TickDamage, potency );
            continue;
          }
          if( m_groundAOE.actionId == 188 )
          {
            auto owner = m_sourceActor->getAsPlayer();
            auto member = pChara->getAsPlayer();
            if( owner && member && ( member == owner ||
                ( owner->getPartyId() && member->getPartyId() == owner->getPartyId() ) ) &&
                owner->canResolveAction( *member ) )
            {
              if( auto soil = member->getStatusEffectById( 299 ) )
                soil->refresh( 3200 );
              else
                statusEffectMgr.applyStatusEffect( owner, member, 299, 3200, 0,
                  { { Common::ParamModifier::DamageTakenPercent, -10 } }, 32769, false );
            }
            continue;
          }
          // We assume the correct stats based on role
          // todo: Find out what we do with BNpcs. They use STR for now
          auto wepDmg = m_sourceActor->getPhysicalWeaponDamage();
          Common::BaseParam calcStat = Common::BaseParam::Strength;

          if( auto player = m_sourceActor->getAsPlayer() )
          {
            switch( Common::Role role = player->getRole() )
            {
              case Common::Role::Melee:
              {
                if(player->getClass() == Common::ClassJob::Rogue || player->getClass() == Common::ClassJob::Ninja)
                {
                  calcStat = Common::BaseParam::Dexterity;
                }
                break;
              }
              case Common::Role::RangedPhysical:
              {
                calcStat = Common::BaseParam::Dexterity;
                break;
              }
              case Common::Role::RangedMagical:
              case Common::Role::Healer:
              {
                wepDmg = player->getMagicalWeaponDamage();
                calcStat = Common::BaseParam::Intelligence;
                break;
              }
              default:
                calcStat = Common::BaseParam::Strength;
            }
          }

          switch( m_groundAOE.aoeType )
          {
            case Common::GroundAOEType::Damage:
            {
              // no dots on allies
              if( pBattalionFilter->isApplicable( m_sourceActor, pChara ) ||
                pPartyFilter->isApplicable( m_sourceActor, pChara ) || m_sourceActor == pChara )
                continue;

              const bool doton = m_groundAOE.actionId == 2270;
              if( doton && ( !m_sourceActor->isHostile( *pChara ) || !m_sourceActor->canResolveAction( *pChara ) ) ) continue;
              auto dmg = Math::CalcStats::calcActionDamage( *m_sourceActor, potency, calcStat, wepDmg, 0, doton && m_param == 1 );
              float damageVal = dmg.first;
              if( doton )
              {
                if( auto foe = pChara->getStatusEffectById( 140 ) ) damageVal *= 1.f + foe->getParam() / 100.f;
                if( pChara->hasStatusEffect( 638 ) ) damageVal *= 1.1f;
                if( auto enemy = pChara->getAsBNpc(); enemy && !enemy->getRank() && !enemy->hasStatusEffect( 187 ) )
                {
                  if( auto heavy = pChara->getStatusEffectById( 502 ) ) heavy->refresh( 3200 );
                  else statusEffectMgr.applyStatusEffect( m_sourceActor, pChara, 502, 3200, 40, {}, 32770, false );
                }
              }
              Common::CalcResultType damageType = dmg.second;

              statusEffectMgr.damage( m_sourceActor, pChara, static_cast< int32_t >( damageVal ) );
              if( m_groundAOE.actionId == 179 && pChara->isAlive() && !pChara->hasStatusEffect( 9 ) )
                statusEffectMgr.applyStatusEffect( m_sourceActor, pChara, 9, 3200, 5, {}, 32770, false );
              break;
            }
            case Common::GroundAOEType::Heal:
            {
              // dont wanna heal enemies
              if( !pPartyFilter->isApplicable( m_sourceActor, pChara ) )
                continue;

              auto heal = Math::CalcStats::calcActionHealing( *m_sourceActor, potency, wepDmg );
              float healVal = heal.first;
              Common::CalcResultType healType = heal.second;

              statusEffectMgr.heal( m_sourceActor, pChara, static_cast< uint32_t >( healVal ) );
              break;
            }
          }
        }
      }
    }
  }
}

uint32_t Sapphire::StatusEffect::StatusEffect::getSrcActorId() const
{
  return m_sourceActor->getId();
}

Sapphire::Entity::CharaPtr Sapphire::StatusEffect::StatusEffect::getSrcActor() const
{
  return m_sourceActor;
}

uint32_t Sapphire::StatusEffect::StatusEffect::getTargetActorId() const
{
  return m_targetActor->getId();
}

uint16_t Sapphire::StatusEffect::StatusEffect::getParam() const
{
  return m_param;
}

const std::unordered_map< Common::ParamModifier, int32_t >& Sapphire::StatusEffect::StatusEffect::getModifiers() const
{
  return m_modifiers;
}

void Sapphire::StatusEffect::StatusEffect::setModifier( Common::ParamModifier paramModifier, int32_t value )
{
  m_modifiers[ paramModifier ] = value;

  if( auto pPlayer = m_targetActor->getAsPlayer(); pPlayer )
    Common::Service< World::Manager::PlayerMgr >::ref().sendDebug( *pPlayer, "Modifier: {}, value: {}", static_cast< int32_t >( paramModifier ),
                                                                   pPlayer->getModifier( paramModifier ) );
}

void Sapphire::StatusEffect::StatusEffect::delModifier( Common::ParamModifier paramModifier )
{
  if( m_modifiers.find( paramModifier ) == m_modifiers.end() )
    return;

  m_modifiers.erase( paramModifier );

  if( auto pPlayer = m_targetActor->getAsPlayer(); pPlayer )
    Common::Service< World::Manager::PlayerMgr >::ref().sendDebug( *pPlayer, "Modifier: {}, value: {}", static_cast< int32_t >( paramModifier ),
                                                                   pPlayer->getModifier( paramModifier ) );
}

namespace
{
  void updateHeavySpeed( const Sapphire::Entity::CharaPtr& target )
  {
    auto npc = target->getAsBNpc();
    if( !npc || npc->getAgentId() == -1 || npc->getState() != Sapphire::Entity::BNpcState::Combat )
      return;
    auto& territories = Sapphire::Common::Service< Sapphire::World::Manager::TerritoryMgr >::ref();
    auto zone = territories.getTerritoryByGuId( npc->getTerritoryId() );
    if( zone && zone->getNaviProvider() )
      zone->getNaviProvider()->updateAgentParameters( npc->getAgentId(), npc->getRadius(), true, npc->getRunSpeed() );
  }
}

void Sapphire::StatusEffect::StatusEffect::applyStatus()
{
  m_startTime = Util::getTimeMs();

  if( m_modifiers.empty() )
  {  
    for( const auto& mod : m_statusModifiers )
    {
      if( mod.modifier == Common::ParamModifier::TickDamage || mod.modifier == Common::ParamModifier::TickHeal ||
          ( ( m_id == 154 || m_id == 842 || m_id == 833 ) && mod.modifier == Common::ParamModifier::Refresh ) )
        registerTickEffect( mod.modifier, mod.value );
      else if( mod.modifier == Common::ParamModifier::MagicBarrier || mod.modifier == Common::ParamModifier::DamageBarrier )
        setModifier( mod.modifier, static_cast< int32_t >( m_targetActor->getMaxHp() * ( mod.value / 100.f ) ) );
      else
        setModifier( mod.modifier, mod.value );
    }
  }

  const auto previousMaxHp = m_targetActor->getMaxHp();
  m_targetActor->calculateStats();
  // Thrill of Battle restores only the actual gain, including rounding and stance modifiers.
  if( m_id == 87 && m_targetActor->isPlayer() && m_targetActor->isAlive() && m_targetActor->getMaxHp() > previousMaxHp )
    m_targetActor->heal( m_targetActor->getMaxHp() - previousMaxHp );
  if( m_id == 848 && m_targetActor->isPlayer() )
    World::Action::Astrologian::pulse( *m_targetActor->getAsPlayer() );

  if( m_id == 240 || m_id == 14 || m_id == 502 )
    updateHeavySpeed( m_targetActor );
  Common::Service< World::WorldServer >::ref().statusEffectEvents().applied.publish( { *m_targetActor, m_id } );
}

void Sapphire::StatusEffect::StatusEffect::removeStatus()
{
  m_modifiers.clear();
  if( m_id == 751 ) m_targetActor->removeSingleStatusEffectById( 752 );
  if( ( m_id >= 920 && m_id <= 925 ) || ( m_id >= 913 && m_id <= 918 && Util::getTimeMs() >= m_startTime + m_duration ) )
    if( auto player = m_targetActor->getAsPlayer() )
    {
      player->setRecastGroup( m_id >= 920 ? 3 : 2, 30.f );
      Network::Util::Packet::sendRecastGroups( *player );
    }
  // Completing ninjutsu starts the normal action recast. Natural expiry
  // has no action packet, so publish the same cooldown explicitly.
  if( m_id == World::Action::Ninja::Mudra && Util::getTimeMs() >= m_startTime + m_duration )
    if( auto player = m_targetActor->getAsPlayer() )
    {
      player->setRecastGroup( World::Action::Ninja::MudraSlot, 20.f );
      Network::Util::Packet::sendRecastGroups( *player );
    }
  if( m_id == 240 || m_id == 14 || m_id == 502 )
    updateHeavySpeed( m_targetActor );
  if( m_id == 170 && m_targetActor->isAlive() && m_targetActor->isPlayer() )
    Common::Service< World::Manager::StatusEffectMgr >::ref().applyStatusEffectSelf(
      m_targetActor, 171, 60000, 0, {}, 32770, false );
  if( m_id == 182 && m_targetActor->isAlive() && m_targetActor->isBattleNpc() )
    Common::Service< World::Manager::StatusEffectMgr >::ref().applyStatusEffectSelf(
      m_targetActor, 410, 60000, 0, {}, 32769, false );
  // Canceling Deliverance from the status bar also ends Abandon.
  if( m_id == 729 && m_targetActor->isPlayer() )
    m_targetActor->removeStatusEffectById( { 730, 731, 732, 733, 734 } );

  m_targetActor->calculateStats();

  if( auto pAreaObject = m_targetActor->getAreaObject() )
  {
    if( pAreaObject->getActionId() == m_groundAOE.actionId )
      m_targetActor->removeAreaObject();
  }

  Common::Service< World::WorldServer >::ref().statusEffectEvents().removing.publish( { *m_targetActor, m_id } );
}

uint32_t Sapphire::StatusEffect::StatusEffect::getId() const
{
  return m_id;
}

uint32_t Sapphire::StatusEffect::StatusEffect::getDuration() const
{
  return m_duration;
}

uint32_t Sapphire::StatusEffect::StatusEffect::getTickRate() const
{
  return m_tickRate;
}

uint64_t Sapphire::StatusEffect::StatusEffect::getLastTickMs() const
{
  return m_lastTick;
}

uint64_t Sapphire::StatusEffect::StatusEffect::getStartTimeMs() const
{
  return m_startTime;
}

uint32_t Sapphire::StatusEffect::StatusEffect::getFlag() const
{
  return m_flag;
}

const std::vector< World::Action::StatusModifier >& Sapphire::StatusEffect::StatusEffect::getStatusModifiers() const
{
  return m_statusModifiers;
}

void Sapphire::StatusEffect::StatusEffect::setFlag( uint32_t flag )
{
  m_flag = flag;
}

void Sapphire::StatusEffect::StatusEffect::setLastTick( uint64_t lastTick )
{
  m_lastTick = lastTick;
}

void Sapphire::StatusEffect::StatusEffect::setParam( uint16_t param )
{
  m_param = param;
}

const std::string& Sapphire::StatusEffect::StatusEffect::getName() const
{
  return m_name;
}

uint8_t Sapphire::StatusEffect::StatusEffect::getSlot() const
{
  return m_slot;
}

void Sapphire::StatusEffect::StatusEffect::setSlot( uint8_t slot )
{
  m_slot = slot;
}

void Sapphire::StatusEffect::StatusEffect::refresh()
{
  applyStatus();
}

void Sapphire::StatusEffect::StatusEffect::refresh( uint32_t newDuration )
{
  m_duration = newDuration;
  refresh();
}
