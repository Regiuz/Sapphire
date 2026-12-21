#include "Action.h"
#include "Positionals.h"

#include <Inventory/Item.h>
#include <xiv_offline/OfflineParty.h>
#include <Random/RNGMgr.h>

#include <Exd/ExdData.h>
#include <Util/Util.h>
#include <Util/UtilMath.h>
#include "NpcTiming.h"
#include "Common.h"
#include "Script/ScriptMgr.h"

#include <Math/CalcStats.h>

#include "Actor/Player.h"
#include "Actor/BNpc.h"

#include "Territory/Territory.h"
#include "Navi/NaviProvider.h"
#include "Encounter/Encounter.h"
#include "Territory/InstanceContent.h"

#include "Manager/PlayerMgr.h"
#include "Manager/MgrUtil.h"
#include "Manager/TerritoryMgr.h"

#include "Session.h"
#include "Network/GameConnection.h"
#include <Network/CommonActorControl.h>
#include "Network/PacketWrappers/ActorCastPacket.h"
#include "Network/PacketWrappers/ActorControlPacket.h"
#include "Network/PacketWrappers/ActorControlSelfPacket.h"
#include "Network/PacketWrappers/ActorControlTargetPacket.h"
#include "Network/Util/PacketUtil.h"

#include <Logging/Logger.h>

#include <Util/ActorFilter.h>
#include <Service.h>
#include "WorldServer.h"

#include "StatusEffect/StatusEffect.h"

#include "AI/TargetHelper.h"

using namespace Sapphire;
using namespace Sapphire::Common;
using namespace Sapphire::Network;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets;
using namespace Sapphire::Network::Packets::WorldPackets::Server;
using namespace Sapphire::Network::ActorControl;
using namespace Sapphire::World;
using namespace Sapphire::World::Manager;


Action::Action::Action( Entity::CharaPtr caster, uint32_t actionId, uint16_t requestId ) :
  Action( std::move( caster ), actionId, requestId, nullptr )
{
}

Action::Action::Action( Entity::CharaPtr caster, uint32_t actionId, uint16_t requestId,
                        std::shared_ptr< Excel::ExcelStruct< Excel::Action > > actionData ) :
  m_pSource( std::move( caster ) ),
  m_actionData( std::move( actionData ) ),
  m_id( actionId ),
  m_targetId( 0 ),
  m_startTime( 0 ),
  m_interruptType( Common::ActionInterruptType::None ),
  m_requestId( requestId ),
  m_actionKind( Common::ActionKind::ACTION_KIND_NORMAL )
{
}

uint32_t Action::Action::getId() const
{
  return m_id;
}

uint32_t Action::Action::getResultId() const
{
  return m_resultId;
}

std::shared_ptr< Excel::ExcelStruct< Excel::Action > > Action::Action::getActionData() const
{
  return m_actionData;
}

bool Action::Action::init( uint16_t fallbackPotency, const ActionEntry* enemySkill )
{
  if( !m_actionData )
  {
    // need to get actionData
    auto& exdData = Common::Service< Data::ExdData >::ref();

    auto actionData = exdData.getRow< Excel::Action >( m_id );
    if( !actionData )
      throw std::runtime_error( "No actiondata found!" );

    m_actionData = actionData;
  }
  auto& teriMgr = Common::Service< Manager::TerritoryMgr >::ref();
  auto zone = teriMgr.getTerritoryByGuId( m_pSource->getTerritoryId() );
  m_resultId = zone->getNextActionResultId();

  m_category = static_cast< Common::ActionCategory >( m_actionData->data().Category );
  m_castTimeMs = Math::CalcStats::actionTimeMs( *m_pSource, m_category, m_actionData->data().CastTime * 100 );
  m_recastTimeMs = Math::CalcStats::actionTimeMs( *m_pSource, m_category, m_actionData->data().RecastTime * 100 );
  m_cooldownGroup = m_actionData->data().RecastGroup;
  m_range = m_actionData->data().SelectRange;
  m_effectRange = m_actionData->data().EffectRange;
  m_effectWidth = m_actionData->data().EffectWidth;
  m_castType = static_cast< Common::CastType >( m_actionData->data().EffectType );
  m_aspect = static_cast< Common::ActionAspect >( m_actionData->data().Element );

  // todo: move this to bitset
  m_canTargetSelf = m_actionData->data().SelectMyself;
  m_canTargetParty = m_actionData->data().SelectParty;
  m_canTargetFriendly = m_actionData->data().SelectAlliance;
  m_canTargetHostile = m_actionData->data().SelectEnemy;
  m_canTargetDead = m_castType == CastType::SingleTarget && m_actionData->data().SelectCorpse == 1;

  if( m_range == -1 )
  {
    auto role = Entity::Chara::getClassJobRole( static_cast< ClassJob >( m_actionData->data().UseClassJob ) );
    if( role == Role::None )
      role = m_pSource->getRole();
    m_range = role == Role::RangedPhysical ? 25 : 3;
  }

  m_primaryCostType = static_cast< Common::ActionPrimaryCostType >( m_actionData->data().CostType );
  m_primaryCost = m_actionData->data().CostValue;

  // NPC ground casts snapshot their chosen victim's position at cast start.
  if( !m_castOrigin && ( !m_actionData->data().SelectGround || m_pSource->isBattleNpc() ) && m_targetId && !hasClientsideTarget() )
  {
    if( auto pTarget = m_pSource->lookupTargetById( m_targetId, m_canTargetDead ) )
    {
      m_pos = pTarget->getPos();
      if( m_castType == CastType::SingleTarget )
        m_pTarget = pTarget->getAsChara();
    }
  }

  m_lutEntry = {};
  // A roaming enemy and a scripted encounter can use different versions of the same skill.
  // Catalogue actions can share IDs with player jobs. Their effects replace the job script.
  m_enemySkill = enemySkill && m_pSource->isBattleNpc();
  if( m_enemySkill )
    m_lutEntry = *enemySkill;
  else if( ActionLut::validEntryExists( static_cast< uint16_t >( getId() ) ) )
    m_lutEntry = ActionLut::getEntry( static_cast< uint16_t >( getId() ) );
  else
    m_lutEntry.aggroModifier = 1.f;

  // Enhanced Mantra (PGL trait 33) upgrades the base healing bonus at level 48.
  if( getId() == 65 && m_pSource->isPlayer() && m_pSource->getAsPlayer()->getEffectiveLevel() >= 48 )
    for( auto& status : m_lutEntry.statuses.target )
      for( auto& modifier : status.modifiers )
        if( modifier.modifier == Common::ParamModifier::HealingMagicRecoveryPercent )
          modifier.value = 20;

  // Self-centred area effects can debuff enemies without selecting one or dealing damage.
  if( m_pSource->isBattleNpc() && m_castType != CastType::SingleTarget && !m_canTargetHostile )
  {
    const auto& statuses = m_lutEntry.statuses.target;
    m_canTargetHostile = std::any_of( statuses.begin(), statuses.end(), []( const auto& status ) {
      return ( status.flag & static_cast< uint32_t >( StatusEffectFlag::DebuffCategory ) ) != 0;
    } );
  }

  if( fallbackPotency && !m_lutEntry.isValid() )
    m_lutEntry.potency = fallbackPotency;

  m_actionResultBuilder = make_ActionResultBuilder( m_pSource, getId(), m_lutEntry.aggroModifier, m_resultId, m_requestId );
  if( m_castOrigin )
  {
    m_actionResultBuilder->setCastActorId( getCastActorId() );
    if( m_castActorId && m_targetId == m_castActorId )
      m_actionResultBuilder->setMainTarget( m_castActorId );
    m_actionResultBuilder->setCastPosition( m_pos, Common::Util::floatToUInt16Rot( m_rot ) );
  }
  else if( m_pSource->isBattleNpc() && m_castType != CastType::SingleTarget )
  {
    // Keep the cast origin and heading through the hit, even if enmity changes mid-cast.
    m_rot = m_pSource->getRot();
    const bool directional = isDirectional( m_castType );
    const auto offset = m_pos - m_pSource->getPos();
    if( directional && std::hypot( offset.x, offset.z ) > 0.001f )
      m_rot = std::atan2( offset.x, offset.z );
    m_actionResultBuilder->setCastPosition( m_pos, Common::Util::floatToUInt16Rot( m_rot ) );
    // The first actor hit may be off-axis. Never turn a cleave toward that actor.
    if( directional || m_targetId == m_pSource->getId() )
      m_actionResultBuilder->setMainTarget( m_pSource->getId() );
  }
  addDefaultActorFilters();

  return true;
}

void Action::Action::setPos( const Common::Vector3& pos )
{
  m_pos = pos;
}

const Common::Vector3& Action::Action::getPos() const
{
  return m_pos;
}

void Action::Action::setRot( float rot )
{
  m_rot = rot;
}

float Action::Action::getRot() const
{
  return m_rot;
}

void Action::Action::setTargetId( uint64_t targetId )
{
  m_targetId = targetId;
}

uint64_t Action::Action::getTargetId() const
{
  return m_targetId;
}

bool Action::Action::hasClientsideTarget() const
{
  return m_targetId > 0xFFFFFFFF;
}

bool Action::Action::isInterrupted() const
{
  return m_interruptType != Common::ActionInterruptType::None;
}

int Action::Action::getInterruptTickCount() const
{
  return m_interruptTickCount;
}

void Action::Action::addInterruptTickCount()
{
  m_interruptTickCount++;
}

Common::ActionInterruptType Action::Action::getInterruptType() const
{
  return m_interruptType;
}

void Action::Action::setInterrupted( Common::ActionInterruptType type )
{
  m_interruptType = type;
}

uint32_t Action::Action::getCastTime() const
{
  return m_castTimeMs;
}

uint32_t Action::Action::getDisplayedCastTime() const
{
  // NPC results arrive about 300 ms after the advertised bar ends. Keep the
  // server deadline and explicit script overrides in full milliseconds.
  return m_pSource->isBattleNpc() && m_castTimeMs > 300 ? m_castTimeMs - 300 : m_castTimeMs;
}

void Action::Action::setCastTime( uint32_t castTime )
{
  m_castTimeMs = castTime;
}

bool Action::Action::hasCastTime() const
{
  return m_castTimeMs > 0;
}

bool Action::Action::isAbility() const
{
  return m_category == ActionCategory::Ability;
}

bool Action::Action::isWeaponskill() const
{
  return m_category == ActionCategory::Weaponskill;
}

bool Action::Action::isSpell() const
{
  return m_category == ActionCategory::Spell;
}

uint32_t Action::Action::getCastActorId() const
{
  return m_castActorId ? m_castActorId : m_pSource->getId();
}

Entity::CharaPtr Action::Action::getSourceChara() const
{
  return m_pSource;
}

Entity::CharaPtr Action::Action::getTargetChara() const
{
  return m_pTarget;
}

bool Action::Action::update()
{
  // action has not been started yet
  if( m_startTime == 0 )
    return false;

  if( isInterrupted() )
  {
    interrupt();
    return true;
  }

  auto tickCount = static_cast< time_t >( Common::Util::getTimeMs() );
  auto startTime = static_cast< time_t >( m_startTime );
  uint64_t castTime = m_castTimeMs;

  if( auto player = m_pSource->getAsPlayer() )
  {
    auto lastActionTick = static_cast< time_t >( player->getLastActionTick() );
    uint32_t lastTickMs = 0;
    if( lastActionTick > 0 )
    {
      lastTickMs = static_cast< uint32_t >( std::difftime( tickCount, lastActionTick ) );
      if( lastTickMs > 100 ) //max 100ms
        lastTickMs = 100;
    }

    player->setLastActionTick( tickCount );
    uint64_t delayMs = 100ull - lastTickMs;
    castTime = ( m_castTimeMs + delayMs );
  }

  const auto elapsed = tickCount > startTime ? static_cast< uint64_t >( tickCount - startTime ) : 0;
  m_castTimeRestMs = elapsed < m_castTimeMs ? m_castTimeMs - elapsed : 0;
  if( !hasCastTime() || std::difftime( tickCount, startTime ) > castTime )
  {
    execute();
    return true;
  }

  if( !m_pTarget && m_targetId && !hasClientsideTarget() && !m_castOrigin )
  {
    if( auto pTarget = m_pSource->lookupTargetById( m_targetId, m_canTargetDead ) )
      m_pTarget = pTarget->getAsChara();
  }

  if( !checkCast() )
  {
    setInterrupted( Common::ActionInterruptType::RegularInterrupt );
    interrupt();
    return true;
  }

  return false;
}

void Action::Action::start()
{
  assert( m_pSource );
  m_startTime = Common::Util::getTimeMs();
  m_castTimeRestMs = m_castTimeMs;

  auto player = m_pSource->getAsPlayer();
  
  if( hasCastTime() )
  {
    if( !m_castOrigin && isDirectional( m_castType ) )
    {
      if( auto npc = m_pSource->getAsBNpc() )
      {
        npc->setRot( m_rot );
        npc->sendPositionUpdate( m_startTime );
      }
    }
    auto castPacket = std::make_shared< ActorCastPacket >( *this );
    server().queueForPlayers( m_pSource->getInRangePlayerIds( m_pSource->isPlayer() ), castPacket );

    if( player )
      player->setCondition( PlayerCondition::Casting );
  }
  
  if( player )
  {
    // EXD groups are one-based. Group zero has no recast slot.
    if( m_cooldownGroup && m_recastTimeMs )
      player->setRecastGroup( m_cooldownGroup - 1, static_cast< float >( m_recastTimeMs ) / 1000.f );

    // ActionStart resolves the slot from the action kind and ID on the client.
    auto pPacket = makeActorControlSelf( player->getId(), ActorControlType::ActionStart, getActionKind(),
                                         getId(), m_recastTimeMs / 10 );
    server().queueForPlayer( player->getCharacterId(), pPacket );
  }

  onStart();

  // instantly finish cast if there's no cast time
  if( !hasCastTime() && !isInterrupted() )
    execute();
}

// These actions announce a mechanic. The encounter controls the
// subsequent add, dash or area attack, so the announcement has no potency.
static bool isEncounterAnnouncement( const Entity::Chara& source, uint32_t action )
{
  if( !source.isBattleNpc() )
    return false;
  return action == 645 || action == 653 || action == 654 || action == 655 || action == 1477 ||
         ( source.getTerritoryTypeId() == 441 && ( action == 3805 || action == 3814 || action == 5013 ) );
}

void Action::Action::onStart()
{
  if( isEncounterAnnouncement( *m_pSource, getId() ) )
    return;
  auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();
  auto player = m_pSource->getAsPlayer();

  // check the lut too and see if we have something usable, otherwise cancel the cast
  if( !m_enemySkill && !scriptMgr.onStart( *this ) && !m_lutEntry.isValid() )
  {
    // script not implemented and insufficient lut data (no potencies)
    interrupt();

    if( player )
    {
      Manager::PlayerMgr::sendUrgent( *player, "Action not implemented, missing script/lut entry for action#{0}", getId() );
      player->setCurrentAction( nullptr );
    }

    return;
  }

}

void Action::Action::interrupt()
{
  assert( m_pSource );
  if( m_interruptType == ActionInterruptType::None )
    m_interruptType = ActionInterruptType::RegularInterrupt;
  // things that aren't players don't care about cooldowns and state flags
  if( m_pSource->isPlayer() )
  {
    auto pPlayer = m_pSource->getAsPlayer();

    // todo: reset cooldown for actual player

    // reset state flag
    //player->unsetStateFlag( PlayerStateFlag::Occupied1 );
    pPlayer->setLastActionTick( 0 );
    pPlayer->removeCondition( PlayerCondition::Casting );
  }

  if( hasCastTime() && ( !m_castOrigin || m_castActorId ) )
  {
    uint8_t interruptEffect = 0;
    if( m_interruptType == ActionInterruptType::DamageInterrupt )
      interruptEffect = 1;

    // Note: When cast interrupt from taking too much damage, set the last value to 1.
    // This enables the cast interrupt effect.
    // todo: use the correct interrupt effect for players locked out
    auto control = makeActorControl( getCastActorId(), ActorControlType::CastInterrupt, 0x219, 1, m_id, interruptEffect );

    server().queueForPlayers( m_pSource->getInRangePlayerIds( true ), control );
  }

  onInterrupt();
  addInterruptTickCount();
}

void Action::Action::onInterrupt()
{
  auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();
  if( !m_enemySkill )
    scriptMgr.onInterrupt( *this );
}

void Action::Action::execute()
{
  assert( m_pSource );

  // Paralysis can interrupt a combat action before it spends resources.
  if( !m_castOrigin && m_pSource->isPlayer() && ( isSpell() || isWeaponskill() || isAbility() ) &&
      m_pSource->hasStatusEffect( 17 ) &&
      Common::Service< Common::Random::RNGMgr >::ref().getRandGenerator< int >( 1, 100 ).next() <= 20 )
  {
    interrupt();
    return;
  }

  if( !checkCast() || ( !m_castOrigin && !consumeResources() ) )
  {
    interrupt();
    return;
  }

  if( hasCastTime() && m_pSource->isPlayer() )
  {
    auto pPlayer = m_pSource->getAsPlayer();
    pPlayer->setLastActionTick( 0 );
    pPlayer->removeCondition( PlayerCondition::Casting );
  }

  if( isCorrectCombo() )
  {
    if( auto player = m_pSource->getAsPlayer() )
      Manager::PlayerMgr::sendDebug( *player, "action combo success from action#{0}", player->getLastComboActionId() );
  }

  if( !hasClientsideTarget() )
    buildActionResults();
  else if( auto player = m_pSource->getAsPlayer() )
    server().playerEvents().eventObjectHit.publish( { *player, m_targetId, getId() } );

  // The action slot clears on this tick. Preserve the omen heading independently
  // of hit targets, including a complete miss, without holding the parent of a subactor.
  if( !m_castOrigin && hasCastTime() && !isInterrupted() && isDirectional( m_castType ) )
    if( auto npc = m_pSource->getAsBNpc() )
      npc->finishDirectionalCast( getId() );

  // Resolve only after a completed cast has emitted its results, even if everyone dodged.
  if( m_lutEntry.selfDestruct && !isInterrupted() && m_pSource->isAlive() )
  {
    m_pSource->takeDamage( m_pSource->getHp(), false );
    return;
  }

  // A subactor has no combo or consumable status of its own.
  if( m_castOrigin )
    return;

  if( isWeaponskill() && !m_actionData->data().ComboContinue )
  {
    // potential combo starter or correct combo from last action, must hit something to progress combo
    if( !m_hitActors.empty() && ( !isComboAction() || isCorrectCombo() ) )
      m_pSource->setLastComboActionId( getId() );
    else // clear last combo action if the combo breaks
      m_pSource->setLastComboActionId( 0 );
  }

  m_pSource->removeStatusEffectByFlag( Common::StatusEffectFlag::RemoveOnActionUse );
}

std::pair< uint32_t, Common::CalcResultType > Action::Action::calcDamage( uint32_t potency, bool forceCritical )
{
  // NOTE: we truncate the float to uint32_t here (not round it), the game works the same way (supposedly)
  auto truncate = []( const std::pair< float, Common::CalcResultType >& dmg ) {
    return std::make_pair( static_cast< uint32_t >( dmg.first ), dmg.second );
  };

  const auto role = Entity::Chara::getClassJobRole( static_cast< ClassJob >( m_actionData->data().UseClassJob ) );
  const bool magical = ( isSpell() || isAbility() ) && ( role == Role::RangedMagical || role == Role::Healer );
  auto calcStat = magical ? BaseParam::Intelligence : BaseParam::Strength;
  if( !magical && m_pSource->getPrimaryStat() == BaseParam::Dexterity )
    calcStat = BaseParam::Dexterity;

  const auto wepDmg = magical ? m_pSource->getMagicalWeaponDamage() : m_pSource->getPhysicalWeaponDamage();
  if( m_category == ActionCategory::Autoattack && m_pSource->isPlayer() )
    return truncate( Math::CalcStats::calcAutoAttackDamage( *m_pSource->getAsPlayer(), calcStat, wepDmg ) );

  // Estimate potency from unblocked hits in the level 16 capture. These
  // actions use a shared LUT, including two strengths of Deepcroft miteling.
  if( auto npc = m_pSource->getAsBNpc(); npc && npc->getTerritoryTypeId() == 164 )
  {
    if( getId() == npc->getAutoAttackId() )
    {
      switch( npc->getBNpcBaseId() )
      {
        case 126: case 127: potency = 50; break;
        case 567: potency = 380; break;
        case 1349: case 1350: case 1388: potency = 235; break;
        default: potency = 150; break;
      }
    }
    else if( getId() == 966 ) // Fire
      potency = 140;
    else if( getId() == 722 ) // True Thrust
      potency = 200;
    else if( getId() == 988 ) // Drain Touch
      potency = 350;
  }

  return truncate( Math::CalcStats::calcActionDamage( *m_pSource, potency, calcStat, wepDmg, static_cast< uint8_t >( m_aspect ), forceCritical ) );
}

std::pair< uint32_t, Common::CalcResultType > Action::Action::calcHealing( uint32_t potency )
{
  auto wepDmg = 1.f;

  if( auto player = m_pSource->getAsPlayer() )
  {
    auto item = player->getEquippedWeapon();
    assert( item );

    auto role = player->getRole();
    if( role == Common::Role::RangedMagical || role == Common::Role::Healer )
      wepDmg = item->getMagicalDmg();
    else
      wepDmg = item->getPhysicalDmg();
  }

  return Math::CalcStats::calcActionHealing( *m_pSource, potency, wepDmg );
}

namespace
{
  // Use the ordinary same-zone position update for a player. Companions
  // also need their navigation agent moved or it walks them back next tick.
  void drawIn( Entity::Chara& caster, Entity::Player& victim )
  {
    if( !caster.isBattleNpc() || !caster.canResolveAction( victim ) || !caster.isHostile( victim ) )
      return;

    const auto origin = caster.getPos();
    const auto from = victim.getPos();
    const auto offset = from - origin;
    const auto distance = std::hypot( offset.x, offset.z );
    const auto stop = caster.getRadius() + victim.getRadius() + 0.5f;
    if( distance <= stop )
      return;
    auto landing = origin;
    landing.x += offset.x * stop / distance;
    landing.z += offset.z * stop / distance;

    auto zone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByGuId( caster.getTerritoryId() );
    if( !zone )
      return;
    auto nav = zone->getNaviProvider();
    if( nav && !nav->visible( origin, from, victim.getId() ) )
      return;
    if( nav && nav->hasNaviMesh() )
    {
      const auto floor = nav->findNearestPosition( landing.x, landing.y, landing.z );
      // Reject a different floor or a path that would have to go around a wall.
      if( Common::Util::distance( floor, landing ) > 1.5f || !nav->hasLineOfSight( from, floor ) )
        return;
      landing = floor;
    }
    else if( std::abs( offset.y ) > 2.f )
      return;

    if( OfflineParty::isCompanion( victim.getId() ) )
      OfflineParty::displace( victim, landing );
    else
      victim.setPos( landing, false, true );
  }
}

void Action::Action::buildActionResults()
{
  if( isEncounterAnnouncement( *m_pSource, getId() ) )
  {
    // Ensnare explicitly targets a friendly slime, bypassing damage filters.
    auto target = m_pSource->lookupTargetById( m_targetId );
    if( !target || !target->getAsChara() || !target->getAsChara()->isAlive() )
    {
      interrupt();
      return;
    }
    m_actionResultBuilder->sendActionResults( { target->getAsChara() } );
    return;
  }
  snapshotAffectedActors( m_hitActors );

  // A target can disappear or become untargetable during the cast (e.g. a closing clam).
  // Single-target damage scripts expect getHitChara() to return a live target.
  if( m_hitActors.empty() && m_castType == Common::CastType::SingleTarget && m_canTargetHostile )
  {
    m_actionResultBuilder->sendActionResults( m_hitActors );
    return;
  }

  auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();
  const bool hasLutEntry = m_lutEntry.isValid();
  const bool hasScript = !m_enemySkill && scriptMgr.onExecute( *this );

  if( !hasScript && !hasLutEntry )
  {
    if( auto player = m_pSource->getAsPlayer() )
      Manager::PlayerMgr::sendUrgent( *player, "missing lut entry for action#{}", getId() );
    return;
  }

  if( !hasScript )
    m_enableGenericHandler = true;

  Network::Util::Packet::sendHudParam( *m_pSource );

  if( !m_enableGenericHandler || !hasLutEntry || m_hitActors.empty() )
  {
    handleStatusEffects();
    if( !m_enemySkill )
      scriptMgr.onAfterBuildEffect( *this );
    // send any effect packet added by script or an empty one just to play animation for other players
    m_actionResultBuilder->sendActionResults( m_hitActors );
    return;
  }

  // no script exists but we have a valid lut entry
  if( auto player = getSourceChara()->getAsPlayer() )
  {
    Manager::PlayerMgr::sendDebug( *player, "Hit target: pot: {} (c: {}, f: {}, r: {}), heal pot: {}, mpp: {}",
                                   m_lutEntry.potency, m_lutEntry.comboPotency, m_lutEntry.flankPotency, m_lutEntry.rearPotency,
                                   m_lutEntry.curePotency, m_lutEntry.restoreMPPercentage );
  }

  const bool combo = isCorrectCombo();
  constexpr uint32_t LifeSurge = 116;
  const bool surge = isWeaponskill() && m_lutEntry.potency && m_pSource->hasStatusEffect( LifeSurge );
  const bool applyAdditionalEffects = !m_lutEntry.potency || !isComboAction() || combo;
  auto potency = combo ? m_lutEntry.comboPotency : m_lutEntry.potency;
  if( m_lutEntry.potencyStatus && m_pSource->hasStatusEffect( m_lutEntry.potencyStatus ) )
  {
    potency = m_lutEntry.enhancedPotency;
    m_pSource->removeSingleStatusEffectById( m_lutEntry.potencyStatus );
  }

  for( auto& pTarget : m_hitActors )
  {
    if( m_lutEntry.potency )
    {
      // 100 Needles and 1000 Needles share a fixed total among actual hits.
      if( ( getId() == 502 || getId() == 503 ) && m_pSource->isBattleNpc() )
      {
        m_actionResultBuilder->fixedDamage( pTarget, potency / static_cast< uint32_t >( m_hitActors.size() ) );
        continue;
      }
      auto hitPotency = potency;
      if( getId() == 651 && m_pSource->isBattleNpc() ) // Geocrush
      {
        const auto distance = Common::Util::distance( m_pos, pTarget->getPos() );
        hitPotency = static_cast< uint32_t >( potency * ( 1.f - std::min( distance / 30.f, 0.65f ) ) );
      }
      if( m_lutEntry.frontPotency || m_lutEntry.flankPotency || m_lutEntry.rearPotency )
      {
        const auto facing = facingFrom( pTarget->getPos(), pTarget->getRot(), m_pSource->getPos() );
        const auto positional = positionalPotency( m_lutEntry, facing );
        // The table gives absolute potency outside a combo. Preserve the combo bonus.
        if( positional > m_lutEntry.potency )
          hitPotency += positional - m_lutEntry.potency;
      }
      const auto damage = calcDamage( hitPotency, surge );
      m_actionResultBuilder->damage( m_pSource, pTarget, damage.first, damage.second );
      if( ( surge || m_lutEntry.drain ) && pTarget == m_hitActors.front() )
      {
        const auto drain = std::min( { damage.first, pTarget->getHp(), m_pSource->getMaxHp() / 10 } );
        if( drain && pTarget->getInvincibilityType() != Common::InvincibilityIgnoreDamage )
          m_actionResultBuilder->heal( pTarget, m_pSource, drain, Common::TypeRecoverHp, ActionResultFlag::EffectOnSource );
        if( surge )
          m_pSource->removeSingleStatusEffectById( LifeSurge );
      }
      if( m_lutEntry.knockback && damage.first && pTarget->isPlayer() )
        m_actionResultBuilder->knockback( pTarget, m_lutEntry.knockback, 0.f );
      if( !applyAdditionalEffects )
        continue;

      if( combo && pTarget == m_hitActors.front() )
        m_actionResultBuilder->comboSucceed( m_pSource );

      if( m_lutEntry.curePotency )
      {
        const auto heal = calcHealing( m_lutEntry.curePotency );
        m_actionResultBuilder->heal( pTarget, m_pSource, heal.first, heal.second, ActionResultFlag::EffectOnSource );
      }

      if( !m_lutEntry.nextCombo.empty() )
        m_actionResultBuilder->startCombo( m_pSource, getId() );
    }
    else if( m_lutEntry.curePotency )
    {
      const auto heal = calcHealing( m_lutEntry.curePotency );
      m_actionResultBuilder->heal( pTarget, pTarget, heal.first, heal.second );
    }

    // Only the first target carries the caster's resource recovery.
    if( m_lutEntry.cleanse && pTarget->isAlive() )
      pTarget->removeSingleStatusEffectByFlag( Common::StatusEffectFlag::CanDispel );

    if( m_lutEntry.interruptCast && pTarget->isBattleNpc() )
    {
      auto pCast = pTarget->getCurrentAction();
      // The ranked Void Soulcounter's Enthunder is interruptible.
      if( pCast && pCast->getCastTimeRest() && !pCast->isInterrupted() &&
          ( !pTarget->getAsBNpc()->getRank() || pCast->getId() == 430 ) )
        pCast->setInterrupted( Common::ActionInterruptType::RegularInterrupt );
    }

    if( pTarget == m_hitActors.front() && m_lutEntry.restoreMPPercentage )
    {
      const auto amount = m_pSource->getMaxMp() * m_lutEntry.restoreMPPercentage / 100;
      m_actionResultBuilder->restoreMP( pTarget, m_pSource, amount, ActionResultFlag::EffectOnSource );
    }
  }

  if( !m_castOrigin && getHitChara()->isHostile( *m_pSource ) )
    m_pSource->removeStatusEffectByFlag( Common::StatusEffectFlag::RemoveOnSuccessfulHit );

  handleStatusEffects();

  if( !m_enemySkill )
    scriptMgr.onAfterBuildEffect( *this );

  m_actionResultBuilder->sendActionResults( m_hitActors );
  if( m_lutEntry.drawIn )
    for( const auto& hit : m_hitActors )
      if( auto victim = hit->getAsPlayer() )
        drawIn( *m_pSource, *victim );
}

void Action::Action::applyStatusEffect( Entity::CharaPtr& target, const StatusEntry& status, bool toSource )
{
  if( status.requiresHit && m_hitActors.empty() )
    return;

  if( status.chance < 100 )
  {
    auto& rngMgr = Common::Service< Common::Random::RNGMgr >::ref();
    if( rngMgr.getRandGenerator< int >( 1, 100 ).next() > status.chance )
      return;
  }

  // Prefer our own instance when different casters can apply the same status.
  Sapphire::StatusEffect::StatusEffectPtr pExisting;
  for( const auto& [ slot, pEffect ] : target->getStatusEffectMap() )
  {
    if( pEffect->getId() != status.id )
      continue;

    if( !pExisting )
      pExisting = pEffect;
    if( pEffect->getSrcActorId() == m_pSource->getId() )
    {
      pExisting = pEffect;
      break;
    }
  }

  if( status.id == 303 && m_pSource->isBattleNpc() )
  {
    const auto stacks = std::min< uint8_t >( 9, pExisting ? pExisting->getParam() + 1 : 1 );
    m_actionResultBuilder->applyStatusEffect( target, status.id, status.duration, stacks, status.modifiers, status.flag );
    return;
  }

  const auto policy = getStatusRefreshPolicy( status.statusRefreshPolicy, toSource );
  auto duration = status.duration;
  bool replace = false;
  switch( policy )
  {
    case StatusRefreshPolicy::Stack:
      break;
    case StatusRefreshPolicy::ReplaceOrApply:
    {
      const bool sameCasterOnly = status.flag & static_cast< uint32_t >( StatusEffectFlag::ReplaceSameCaster );
      replace = pExisting && ( !sameCasterOnly || pExisting->getSrcActorId() == m_pSource->getId() );
      break;
    }
    case StatusRefreshPolicy::Extend:
    case StatusRefreshPolicy::ExtendOrApply:
    {
      if( !pExisting && policy == StatusRefreshPolicy::Extend )
        return;

      const auto now = Common::Util::getTimeMs();
      const auto expires = pExisting ? pExisting->getStartTimeMs() + pExisting->getDuration() : now;
      const auto remaining = expires > now ? expires - now : 0;
      duration = static_cast< uint32_t >( std::min< uint64_t >( duration + remaining, status.maxDuration ) );
      break;
    }
    case StatusRefreshPolicy::Reject:
      if( pExisting )
        return;
      break;
    default:
      // Custom effects are handled by the action script.
      return;
  }

  if( !status.replaces.empty() )
    target->removeStatusEffectById( status.replaces );

  auto ground = status.groundAOE;
  ground.actionId = getId();
  ground.radius = m_effectRange;
  if( toSource && ( status.flag & static_cast< uint32_t >( StatusEffectFlag::GroundTarget ) ) && ground.vfxId )
  {
    const auto potency = ground.aoeType == GroundAOEType::Damage ? m_lutEntry.potency : m_lutEntry.curePotency;
    m_pSource->createAreaObject( getId(), potency, ground.vfxId, m_effectRange, m_pos );
  }

  if( replace )
    m_actionResultBuilder->replaceStatusEffect( pExisting, target, status.id, duration, 0, status.modifiers,
                                                status.flag, toSource, ground );
  else
    m_actionResultBuilder->applyStatusEffect( target, status.id, duration, 0, status.modifiers, status.flag,
                                              toSource, policy != StatusRefreshPolicy::Stack, ground );
}

void Action::Action::handleStatusEffects()
{
  if( !m_actionResultBuilder || ( isComboAction() && !isCorrectCombo() ) )
    return;

  for( const auto& status : m_lutEntry.statuses.caster )
    applyStatusEffect( m_pSource, status, true );

  for( auto& pActor : m_hitActors )
  {
    for( const auto& status : m_lutEntry.statuses.target )
      applyStatusEffect( pActor, status, false );
  }
}

bool Action::Action::checkCast() const
{
  if( getId() == 191 && m_pSource->isPlayer() && m_pSource->getAsPlayer()->isInCombat() ) // Stoneskin II
    return false;
  if( m_pSource->isPlayer() && ( m_pSource->hasStatusEffectByFlag( StatusEffectFlag::LockActions ) ||
                                ( isSpell() && m_pSource->hasStatusEffect( 7 ) ) ||
                                ( isWeaponskill() && m_pSource->hasStatusEffect( 6 ) ) ) )
    return false;
  if( m_canTargetDead && !m_pTarget )
    return false;

  const bool requiresLivingTarget = !m_canTargetDead;
  if( m_pTarget && ( m_pTarget->isAlive() != requiresLivingTarget ||
                     m_pSource->getTerritoryId() != m_pTarget->getTerritoryId() ||
                     m_pSource->getBoundEncounterId() != m_pTarget->getBoundEncounterId() ||
                     !m_pSource->canResolveAction( *m_pTarget, m_canTargetDead ) ) )
    return false;

  // checkCast runs both at cast start and before resources are consumed.
  if( !m_castOrigin && m_pTarget && m_pTarget != m_pSource )
  {
    auto zone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByGuId( m_pSource->getTerritoryId() );
    if( zone && zone->getNaviProvider() &&
        !zone->getNaviProvider()->visible( m_pSource->getPos(), m_pTarget->getPos(), m_pTarget->getId() ) )
      return false;
  }

  return m_enemySkill || Common::Service< Scripting::ScriptMgr >::ref().canCast( *this );
}

bool Action::Action::preCheck()
{
  if( auto pPlayer = m_pSource->getAsPlayer() )
    return playerPreCheck( *pPlayer );

  return checkCast();
}

bool Action::Action::playerPreCheck( Entity::Player& player )
{
  return player.isAlive() && checkCast() && hasResources();
}

uint32_t Action::Action::getAdditionalData() const
{
  return m_additionalData;
}

void Action::Action::setAdditionalData( uint32_t data )
{
  m_additionalData = data;
}

// TODO: write something that can traverse comboparent in action parse
bool Action::Action::isCorrectCombo() const
{
  auto lastActionId = m_pSource->getLastComboActionId();

  if( lastActionId == 0 )
    return false;

  return m_actionData->data().ComboParent == lastActionId;
}

bool Action::Action::isComboAction() const
{
  return m_actionData->data().ComboParent != 0;
}

bool Action::Action::primaryCostCheck( bool subtractCosts )
{
  // 3.3 marks Pod Burst and Sand Pillar (959) as type 2 with zero
  // cost. Rejecting that combination cancels the hit after the telegraph.
  if( m_pSource->isBattleNpc() && static_cast< uint8_t >( m_primaryCostType ) == 2 && !m_primaryCost )
    return true;

  switch( m_primaryCostType )
  {
    case Common::ActionPrimaryCostType::TacticsPoints:
    case Common::ActionPrimaryCostType::TacticsPoints1:
    case Common::ActionPrimaryCostType::Sprint:
    {
      auto curTp = m_pSource->getTp();

      if( curTp < m_primaryCost )
        return false;

      if( subtractCosts )
        m_pSource->setTp( curTp - m_primaryCost );

      return true;
    }

    case Common::ActionPrimaryCostType::MagicPoints:
    {
      auto curMp = m_pSource->getMp();
      
      auto cost = Math::CalcStats::calculateMpCost( *m_pSource, m_primaryCost );

      // Elemental aspect cost modifiers.
      // Modifier order is the same as the action aspect order, so we can just add the action aspect to the enum value of the first modifier to get the correct one.
      auto modifier = static_cast< Common::ParamModifier >( static_cast< uint16_t >( Common::ParamModifier::ElementalNoneMpCostPercent ) + static_cast< uint8_t >( m_aspect ) );
      cost *=  m_pSource->getModifier( modifier );

      if( curMp < static_cast< uint32_t >( cost ) )
        return false;

      if( subtractCosts )
        m_pSource->setMp( curMp - static_cast< uint32_t >( cost ) );

      return true;
    }

    case Common::ActionPrimaryCostType::StatusEffect:
    {
      if( !m_pSource->hasStatusEffect( m_primaryCost ) )
        return false;

      if( subtractCosts )
        m_pSource->removeSingleStatusEffectById( m_primaryCost );

      return true;
    }

    // free casts, likely just pure ogcds
    case Common::ActionPrimaryCostType::None:
    {
      return true;
    }

    default:
      Logger::debug( "Unknown action cost type: {}", static_cast< uint16_t >( m_primaryCostType ) );
      return false;
  }
}

bool Action::Action::secondaryCostCheck( bool subtractCosts )
{
  // todo: these need to be mapped
  return true;
}

bool Action::Action::hasResources()
{
  return primaryCostCheck( false ) && secondaryCostCheck( false );
}

bool Action::Action::consumeResources()
{
  return primaryCostCheck( true ) && secondaryCostCheck( true );
}

bool Action::Action::snapshotAffectedActors( std::vector< Entity::CharaPtr >& actors )
{
  // Gaze attacks keep their normal telegraph. Check the victim's facing
  // when the hit resolves so turning away during the cast still works.
  const auto id = static_cast< uint16_t >( getId() );
  const bool gaze = m_castType == Common::CastType::Cone && ActionShapeLut::validConeEntryExists( id ) &&
                    ActionShapeLut::getConeEntry( id ).gaze;
  for( const auto& actor : m_pSource->getActionTargets( true, m_canTargetDead ) )
  {
    // check for initial target validity based on flags in action exd (pc/enemy/etc.)
    if( !preFilterActor( *actor ) || ( gaze && !actor->getAsChara()->isFacingTarget( *m_pSource, 0.f ) ) )
      continue;

    bool snapshotActor = true;
    for( const auto& filter : m_actorFilters )
    {
      if( !filter->conditionApplies( *actor ) )
      {
        snapshotActor = false;
        break;
      }
    }

    if( snapshotActor )
      actors.push_back( actor->getAsChara() );
  }

  if( auto player = m_pSource->getAsPlayer() )
  {
    Manager::PlayerMgr::sendDebug( *player, "Hit {} actors with {} filters", actors.size(), m_actorFilters.size() );
    for( const auto& actor : actors )
    {
      Manager::PlayerMgr::sendDebug( *player, "hit actor#{}", actor->getId() );
    }
  }

  return !actors.empty();
}

void Action::Action::addActorFilter( World::Util::ActorFilterPtr filter )
{
  m_actorFilters.push_back( std::move( filter ) );
}

bool Action::Action::isAreaAttack() const
{
  return m_pSource->isBattleNpc() && hasCastTime() && !isInterrupted() &&
         m_castType != Common::CastType::SingleTarget && !m_actorFilters.empty() &&
         ( m_canTargetHostile || m_lutEntry.potency > 0 );
}

bool Action::Action::coversPosition( const Common::Vector3& pos ) const
{
  return !m_actorFilters.empty() && std::all_of( m_actorFilters.begin(), m_actorFilters.end(),
    [&]( const auto& pFilter ) { return pFilter->contains( pos ); } );
}

namespace
{
  // Only mechanics explicitly tagged for cover use per-victim visibility.
  // Keep the same filter for damage snapshots and companion hazard previews.
  class TerrainCover final : public World::Util::ActorFilter
  {
    std::shared_ptr< Navi::NaviProvider > m_nav;
    Common::Vector3 m_origin;

  public:
    TerrainCover( std::shared_ptr< Navi::NaviProvider > nav, Common::Vector3 origin ) :
      m_nav( std::move( nav ) ), m_origin( origin ) {}

    bool conditionApplies( Entity::GameObject& actor ) override
    {
      return m_nav->visible( m_origin, actor.getPos(), actor.getId() );
    }

    bool contains( const Common::Vector3& target ) const override
    {
      return m_nav->visible( m_origin, target );
    }
  };

  // The normal Howling Eye's four monoliths aren't part of the static navmesh.
  // Test the segment to the target, so a pillar behind the target gives no cover.
  class MonolithCover final : public World::Util::ActorFilter
  {
    Common::Vector3 m_origin;

  public:
    explicit MonolithCover( Common::Vector3 origin ) : m_origin( origin ) {}

    bool conditionApplies( Entity::GameObject& actor ) override { return contains( actor.getPos() ); }
    bool contains( const Common::Vector3& target ) const override
    {
      static const Common::Vector3 pillars[] = {
        { -4.87f, -1.84f, 5.02f }, { 7.91f, -1.81f, 6.31f },
        { -6.37f, -1.83f, -6.36f }, { 5.83f, -1.86f, -5.60f }
      };
      const auto dx = target.x - m_origin.x;
      const auto dz = target.z - m_origin.z;
      const auto length2 = dx * dx + dz * dz;
      if( length2 < 0.001f )
        return true;
      for( const auto& pillar : pillars )
      {
        const auto x = pillar.x - m_origin.x;
        const auto z = pillar.z - m_origin.z;
        const auto t = ( dx * x + dz * z ) / length2;
        if( t > 0.f && t < 1.f && std::hypot( x - dx * t, z - dz * t ) < 2.f )
          return false;
      }
      return true;
    }
  };
}

void Action::Action::addDefaultActorFilters()
{
  const auto origin = m_castOrigin.value_or( m_pSource->getPos() );
  if( ( getId() == 660 || getId() == 661 ) && m_pSource->isBattleNpc() &&
      m_pSource->getAsBNpc()->getBNpcNameId() == 1644 )
    addActorFilter( std::make_shared< MonolithCover >( origin ) );
  if( auto npc = m_pSource->getAsBNpc(); npc && m_castType != CastType::SingleTarget )
  {
    auto zone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByGuId( npc->getTerritoryId() );
    auto instance = zone ? zone->getAsInstanceContent() : nullptr;
    if( instance && zone->getNaviProvider() )
    {
      const auto usesCover = [&]( const auto& fight ) {
        return fight && fight->getPartyInstruction( *npc, getId() ).response == Encounter::PartyResponse::Cover;
      };
      const auto& fights = zone->getEncounters();
      if( usesCover( instance->getControllerEncounter() ) ||
          std::any_of( fights.begin(), fights.end(), [&]( const auto& pair ) { return usesCover( pair.second ); } ) )
        addActorFilter( std::make_shared< TerrainCover >( zone->getNaviProvider(), origin ) );
    }
  }
  auto aim = m_pos;
  const auto distance = std::hypot( aim.x - origin.x, aim.z - origin.z );
  const auto heading = m_castOrigin ? m_rot : m_pSource->getRot();
  Common::Vector3 direction{ std::sin( heading ), 0.f, std::cos( heading ) };
  if( distance > 0.001f )
  {
    direction.x = ( aim.x - origin.x ) / distance;
    direction.z = ( aim.z - origin.z ) / distance;
  }
  else
  {
    aim.x = origin.x + direction.x;
    aim.z = origin.z + direction.z;
  }

  switch( m_castType )
  {
    case Common::CastType::SingleTarget:
    {
      auto filter = std::make_shared< World::Util::ActorFilterSingleTarget >( static_cast< uint32_t >( m_targetId ) );
      addActorFilter( filter );
      break;
    }
    // todo: what is this CastType::Unknown (5)? seems to be another circular aoe?
    case Common::CastType::Unknown:
    case Common::CastType::Circle:
    {
      const auto radius = m_actionData->data().SelectGround ? m_effectRange : m_effectRange + m_pSource->getRadius();
      // The Dragon's Voice and Eye of the Storm have a safe center.
      const auto inner = getId() == 1105 ? 8.f : getId() == 664 ? 12.f : 0.f;
      auto filter = std::make_shared< World::Util::ActorFilterInRange >( m_pos, radius, inner );
      addActorFilter( filter );
      break;
    }
    case Common::CastType::Box:
    {
      auto filter = std::make_shared< World::Util::ActorFilterBox >( origin, direction, m_effectWidth, m_effectRange + m_pSource->getRadius() );
      addActorFilter( filter );
      break;
    }
    case Common::CastType::Cone:
    {
      // todo: account for Caster radius and Target radius
      ConeEntry shapeEntry = { -0.7853982f, 0.7853982f };
      if( ActionShapeLut::validConeEntryExists( static_cast< uint16_t >( getId() ) ) )
      {
        shapeEntry = ActionShapeLut::getConeEntry( static_cast< uint16_t >( getId() ) );
      }

      auto p1 = m_castOrigin.value_or( m_pSource->getPos() );
      auto p2 = m_pos;
      Logger::debug( "Action#{} Range:{} EffectRange:{} EffectWidth:{} SrcPos:({},{},{}) Pos:({},{},{}) ", m_id, m_range, m_effectRange, m_effectWidth, p1.x, p1.y, p1.z, p2.x, p2.y, p2.z );

      auto rangeFilter = std::make_shared< World::Util::ActorFilterInRange >( m_castOrigin.value_or( m_pSource->getPos() ), m_effectRange + m_pSource->getRadius() );
      addActorFilter( rangeFilter );
      auto coneFilter = std::make_shared< World::Util::ActorFilterCone >( origin, aim, shapeEntry.startAngle, shapeEntry.endAngle );
      addActorFilter( coneFilter );
      break;
    }
    // Type 6 uses a fixed effect radius without adding the caster hitbox
    // (Creeping Darkness, Verge Pulse and Aerial Blast).
    case Common::CastType::Unknown2:
    case Common::CastType::PersistentArea:
    {
      auto filter = std::make_shared< World::Util::ActorFilterInRange >( m_pos, m_effectRange );
      addActorFilter( filter );
      break;
    }

    default:
    {
      Logger::error( "[{}] Action#{} has CastType#{} but that cast type is unhandled. Cancelling cast.",
                     m_pSource->getId(), getId(), static_cast< uint8_t >( m_castType ) );

      interrupt();
    }
  }
}

bool Action::Action::preFilterActor( Entity::GameObject& actor ) const
{
  const auto kind = actor.getObjKind();
  if( kind != ObjKind::BattleNpc && kind != ObjKind::Player )
    return false;

  auto pChara = actor.getAsChara();
  auto pSrc = m_pSource->getAsChara();
  // The gaol absorbs Titan's attacks, including Landslide's knockback.
  if( actor.isPlayer() && pSrc->isBattleNpc() && pSrc->getAsBNpc()->getBNpcNameId() == 1801 &&
      pChara->hasStatusEffect( 292 ) )
    return false;
  if( m_castType == Common::CastType::SingleTarget && m_pSource->isPlayer() )
  {
    if( m_pTarget && pChara != m_pTarget )
      return false;
    return m_canTargetDead ? m_pTarget && !pChara->isAlive() : pChara->isAlive();
  }

  // todo: is this correct?
  auto pEncounterFilter = std::make_shared< World::AI::SameEncounterFilter >();
  if( !pEncounterFilter->isApplicable( pSrc, pChara ) )
    return false;

  bool actorApplicable = false;
  switch( m_lutEntry.targetFilter )
  {
    case Common::TargetFilter::All:
    {
      actorApplicable = true;
      break;
    }
    case Common::TargetFilter::Players:
    {
      // todo: should pets fall under TargetFilter::Players or Allies?
      actorApplicable = kind == ObjKind::Player;
      break;
    }
    case Common::TargetFilter::Allies:
    {
      if( kind == ObjKind::Player )
        actorApplicable = true;
      else if( kind == ObjKind::BattleNpc && pChara->getAsBNpc()->getEnemyType() == 0 )
        actorApplicable = true;
      break;
    }
    case Common::TargetFilter::Party:
    {
      auto caster = m_pSource->getAsPlayer();
      auto member = pChara->getAsPlayer();
      if( !caster || !member || !member->isAlive() ||
          ( member != caster && ( !caster->getPartyId() || caster->getPartyId() != member->getPartyId() ) ) ||
          !caster->canResolveAction( *member ) )
        return false;
      // Area buffs select the caster in the client. The party filter determines recipients.
      if( !m_lutEntry.statuses.target.empty() )
        return getId() != 191 || !member->isInCombat();
      actorApplicable = true;
      break;
    }
    case Common::TargetFilter::Enemies:
    {
      actorApplicable = kind == ObjKind::BattleNpc && pChara->getAsBNpc()->getEnemyType() != 0;
      break;
    }
  }
  
  if( pChara->isAlive() && ( m_lutEntry.curePotency > 0 || m_canTargetFriendly ) && m_pSource->isFriendly( *pChara ) )
    return actorApplicable;

  if( pChara->isAlive() && ( m_lutEntry.potency > 0 || m_canTargetHostile ) && m_pSource->isHostile( *pChara ) )
    return actorApplicable;

  return false;
}

std::vector< Entity::CharaPtr >& Action::Action::getHitCharas()
{
  return m_hitActors;
}

Entity::CharaPtr Action::Action::getHitChara()
{
  if( !m_hitActors.empty() )
    return m_hitActors.at( 0 );
  return nullptr;
}

Action::ActionResultBuilderPtr Action::Action::getActionResultBuilder()
{
  return m_actionResultBuilder;
}

uint8_t Action::Action::getActionKind() const
{
  return m_actionKind;
}

void Action::Action::setActionKind( uint8_t actionKind )
{
  m_actionKind = actionKind;
}

uint64_t Action::Action::getCastTimeRest() const
{
  return m_castTimeRestMs;
}

void Action::Action::enableGenericHandler()
{
  m_enableGenericHandler = true;
}
