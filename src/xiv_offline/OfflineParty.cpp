#include "OfflineParty.h"
#include "OfflineMode.h"
#include "OfflineRules.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <thread>

#include <Exd/ExdData.h>
#include <Logging/Logger.h>
#include <Network/CommonActorControl.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include "OfflineRoster.h"
#include "OfflineGear.h"
#include <Service.h>
#include <Util/Util.h>
#include <Util/UtilMath.h>

#include "Action/Action.h"
#include "Action/Resurrection.h"
#include "Actor/BNpc.h"
#include "Actor/Player.h"
#include "CompanionCombat.h"
#include "CompanionGear.h"
#include "CompanionNavigation.h"
#include "Event/EventDefs.h"
#include "Inventory/Item.h"
#include "Inventory/ItemContainer.h"
#include "Manager/ActionMgr.h"
#include "Encounter/Encounter.h"
#include "Script/ScriptMgr.h"
#include "Notifications/PlayerEvents.h"
#include "Actor/EventObject.h"
#include "Encounter/TimelinePack.h"
#include "Encounter/TimelineActor.h"
#include "Encounter/Timepoint.h"
#include "Network/PacketWrappers/NpcSpawnPacket.h"
#include "Manager/ChatChannelMgr.h"
#include "Manager/EventMgr.h"
#include "Manager/PartyMgr.h"
#include "Manager/PlayerMgr.h"
#include "Manager/QuestMgr.h"
#include "Manager/TaskMgr.h"
#include "Manager/TerritoryMgr.h"
#include "Manager/FateMgr.h"
#include "tests/FateSmokeTest.h"
#include "Math/CalcStats.h"
#include "Network/PacketWrappers/ConditionPacket.h"
#include "Network/PacketWrappers/HudParamPacket.h"
#include "Network/PacketWrappers/ModelEquipPacket.h"
#include "Network/PacketWrappers/MoveActorPacket.h"
#include "Network/PacketWrappers/PlayerSpawnPacket.h"
#include "Network/Util/PacketUtil.h"
#include "Territory/InstanceObjectCache.h"
#include "Territory/QuestBattle.h"
#include "Territory/Territory.h"
#include "WorldServer.h"

using namespace Sapphire;
using namespace Sapphire::World;
using namespace Sapphire::Network::Packets::WorldPackets::Server;

namespace OfflineRoster = Sapphire::Common::OfflineRoster;
namespace fs = std::filesystem;

namespace
{
  bool testPlayerConditions( Entity::Player& player )
  {
    using Flag = Common::PlayerCondition;
    using Handler = Event::EventHandler;
    auto& events = Common::Service< Manager::EventMgr >::ref();
    const auto initial = player.getConditions();
    if( initial[ 2 ] != 0x02 || player.isInCombat() )
      return false;
    player.setConditions( { Flag::Unconscious, Flag::Jumping, Flag::Mounting, Flag::Count, static_cast< Flag >( 255 ) } );
    if( initial != player.getConditions() )
      return false;
    player.setConditions( { Flag::InCombat, Flag::Casting, Flag::BoundByDuty, Flag::BetweenAreas } );
    player.setCondition( Flag::InCombat );
    ConditionPacket packet( player );
    const auto& data = packet.data();
    if( data.flags[ 2 ] != 0x0c || data.flags[ 3 ] != 0x04 || data.flags[ 4 ] != 0x20 || data.padding )
      return false;
    player.removeCondition( Flag::InCombat );
    player.removeCondition( Flag::BetweenAreas );
    if( !player.hasCondition( Flag::OutOfCombat ) || player.isInCombat() )
      return false;

    constexpr uint32_t talk = 0x90001;
    constexpr uint32_t nested = 0xb0001;
    constexpr uint32_t quest = 0x10001;
    events.eventStart( player, player.getId(), talk, Handler::Talk, 0, 0 );
    events.playScene( player, talk, 1, CONDITION_CUTSCENE );
    if( !player.hasCondition( Flag::InNpcEvent ) || !player.hasCondition( Flag::OccupiedInCutscene ) ||
        player.hasCondition( Flag::WatchingCutscene ) || !player.isInCutscene() )
      return false;
    events.eventStart( player, player.getId(), nested, Handler::Nest, 0, 0 );
    events.playScene( player, nested, 2, 0 );
    events.eventFinish( player, nested, 1 );
    if( !player.isInCutscene() || !player.hasCondition( Flag::Casting ) || player.getEventCount() != 1 )
      return false;
    events.eventStart( player, player.getId(), nested, Handler::Nest, 0, 0,
                       [ &events, nested ]( Entity::Player& actor, uint64_t ) {
                         events.eventStart( actor, actor.getId(), nested, Handler::Nest, 0, 0 );
                         events.playScene( actor, nested, 4, CONDITION_CUTSCENE );
                       } );
    events.eventFinish( player, nested, 1 );
    if( !player.getEvent( nested ) || !player.getEvent( nested )->isCutscene() )
      return false;
    events.eventFinish( player, nested, 1 );
    events.playScene( player, talk, 3, 0 );
    if( player.isInCutscene() || !player.isOccupiedByEvent() )
      return false;
    events.handleReturnEventScene( player, talk, 3, 0, 0, {} );
    if( player.isOccupiedByEvent() || !player.hasCondition( Flag::Casting ) || !player.hasCondition( Flag::BoundByDuty ) )
      return false;
    player.removeCondition( Flag::Casting );
    player.removeCondition( Flag::BoundByDuty );

    // Both cutscene variants can outlive an ordinary server event.
    for( auto flag : { Flag::WatchingCutscene, Flag::WatchingCutscene70 } )
    {
      player.setCondition( flag );
      events.eventStart( player, player.getId(), talk, Handler::Talk, 0, 0 );
      events.playScene( player, talk, 5, CONDITION_CUTSCENE );
      events.handleReturnIntAndStringEventScene( player, talk, 5, "", 0 );
      if( !player.isInCutscene() || player.hasCondition( Flag::OccupiedInCutscene ) || player.getEventCount() )
        return false;
      player.removeCondition( flag );
    }

    events.eventStart( player, player.getId(), quest, Handler::EnterTerritory, 0, 0 );
    if( !player.hasCondition( Flag::TerritoryEvent ) )
      return false;
    events.eventFinish( player, quest, 1 );
    events.eventStart( player, player.getId(), quest, Handler::Talk, 0, 0 );
    if( !player.hasCondition( Flag::InQuestEvent ) )
      return false;
    events.eventStart( player, player.getId(), talk, Handler::Talk, 0, 0 );
    events.handleReturnStringEventScene( player, talk, 1, "" );
    if( !player.hasCondition( Flag::InQuestEvent ) || player.hasCondition( Flag::InNpcEvent ) )
      return false;
    events.eventFinish( player, quest, 1 );

    for( bool interrupt : { false, true } )
    {
      events.eventStart( player, player.getId(), talk, Handler::Talk, 0, 0 );
      events.eventActionStart( player, talk, 1, nullptr, nullptr, 0 );
      auto pAction = player.getCurrentAction();
      if( !pAction || player.getConditions()[ 2 ] != 0x42 || player.hasCondition( Flag::Casting ) )
        return false;
      if( interrupt )
        pAction->interrupt();
      else
        pAction->execute();
      player.setCurrentAction( nullptr );
      if( player.getEventCount() || player.getConditions() != initial )
        return false;
    }
    Logger::info( "3.3 condition packet, nested scenes, quest occupation and event actions passed" );
    return true;
  }

  enum class TravelMode
  {
    Follow,
    WaitInTown,
    StayOutside
  };

  struct Companion {
    Entity::PlayerPtr pActor;
    CompanionGear gear;
    std::string path;
    uint64_t nextAction = 0;
    uint64_t nextSwing = 0;
    CompanionCombat::Recasts recasts;
    uint64_t raisePendingUntil = 0;
    std::weak_ptr< Entity::Chara > pCastTarget;
    bool combatCast = false;
    uint64_t nextGuard = 0;
    uint64_t shieldUntil = 0;
    uint32_t shield = 0;
    // The actor carries the effective level. EXP and saves use the earned job level.
    uint8_t earnedLevel = 1;
    bool visible = false;

    void cancelCast()
    {
      if( !pActor )
        return;
      if( auto pAction = pActor->getCurrentAction() )
      {
        pAction->interrupt();
        pActor->setCurrentAction( nullptr );
      }
    }

    void leaveCombat()
    {
      if( !pActor )
        return;
      cancelCast();
      for( const auto& pEnemy : pActor->getHateList() )
      {
        if( pEnemy && pEnemy->isBattleNpc() )
          pEnemy->getAsBNpc()->deaggro( pActor );
      }
      pActor->setAutoattack( false );
      pActor->removeCondition( Common::PlayerCondition::InCombat );
      pActor->setStance( Common::Stance::Passive );
      pActor->setTargetId( Common::INVALID_GAME_OBJECT_ID64 );
      shield = 0;
    }

    void detach()
    {
      leaveCombat();
      if( pActor )
        pActor->clearInRangeSet();
    }

    void clearEffects()
    {
      // Self buffs such as Umbral Ice retain a reference to their caster.
      if( pActor )
      {
        while( !pActor->getStatusEffectMap().empty() )
          pActor->removeStatusEffect( pActor->getStatusEffectMap().begin()->first, false );
      }
    }
  };

  struct Roster {
    std::weak_ptr< Entity::Player > pOwner;
    std::array< Companion, OfflineRoster::suggestions.size() > companions{};
    OfflineRoster::Lineup lineup{};
    std::set< int > unlocked;
    std::unique_ptr< CompanionNavigation > pNavigation;
    std::weak_ptr< Entity::BNpc > pLastKill;
    uint32_t lastDeathTime = 0;
    uint64_t nextUpdate = 0;
    uint64_t nextRosterCheck = 0;
    uint64_t nextUnlockCheck = 0;
    fs::file_time_type lineupTime{};
    uint64_t party = 0;
    uint32_t territory = 0;
    TravelMode travel = TravelMode::StayOutside;
    Common::Vector3 waitingPoint{};
    bool navigationPending = false;
    bool raiseOffered = false;
    bool loaded = false;
    int lastJob = -1;
    uint8_t levelCap = 0;
  };

  // World tick, kill and logout events run on the same thread.
  std::map< uint64_t, Roster > rosters;
  const bool enabled = Common::isOfflineSession();
  std::string partyFolder = "../../../local/party/";
  constexpr uint32_t FIRST_COMPANION_ID = 0x1fff0000;

  auto& getExdData()
  {
    return Common::Service< Data::ExdData >::ref();
  }

  auto& getPartyMgr()
  {
    return Common::Service< Manager::PartyMgr >::ref();
  }

  auto& getWorldServer()
  {
    return Common::Service< WorldServer >::ref();
  }

  std::shared_ptr< MoveActorPacket > moveCompanion( Entity::Player& member, const Common::Vector3& dest, float speed )
  {
    const auto& pos = member.getPos();
    if( std::hypot( dest.x - pos.x, dest.z - pos.z ) > 0.01f )
    {
      const auto turn = std::atan2( dest.x - pos.x, dest.z - pos.z ) - member.getRot();
      const auto heading = member.getRot() + std::remainder( turn, 2.f * PI ) * 0.72f;
      member.setRot( std::remainder( heading, 2.f * PI ) );
    }

    // Player::setPos broadcasts a warp even with spatial updates disabled.
    // Only send ActorMove so the client can interpolate from the previous point.
    member.Chara::setPos( dest, false );
    const auto gait = speed < 3.1f ? Common::MoveType::Walking : Common::MoveType::Running;
    const auto pace = static_cast< uint8_t >( std::clamp( std::lround( speed * 10.f ), 0L, 255L ) );
    return std::make_shared< MoveActorPacket >( member, 0x7f, gait, 0, pace );
  }

  // Use a wide intermediate for high HP values and allow partially initialized actors.
  int getHpPercent( const Entity::Chara& chara )
  {
    return chara.getMaxHp() ? static_cast< int >( 100ULL * chara.getHp() / chara.getMaxHp() ) : 100;
  }

  constexpr uint16_t stoneskin = 129;

  // Sapphire has no Stoneskin script or effect in the action table. Keep the
  // companion barrier, but use the actual cast, resource cost and result packet.
  class GuardAction : public Action::Action
  {
  public:
    GuardAction( Entity::PlayerPtr pMember, Entity::PlayerPtr pOwner ) :
      Action( pMember, stoneskin, 0 )
    {
      m_pTarget = pOwner;
      setTargetId( pOwner->getId() );
      setPos( pOwner->getPos() );
      setRot( pMember->getRot() );
    }

    void onStart() override
    {
    }

    void execute() override
    {
      if( !consumeResources() )
      {
        interrupt();
        return;
      }

      auto pMember = m_pSource->getAsPlayer();
      pMember->setLastActionTick( 0 );
      pMember->removeCondition( Common::PlayerCondition::Casting );
      getActionResultBuilder()->sendActionResults( { m_pTarget } );
    }
  };

  uint16_t getAreaHeal( Common::ClassJob job )
  {
    switch( job )
    {
      case Common::ClassJob::Conjurer:
      case Common::ClassJob::Whitemage:
        return 124;// Medica
      case Common::ClassJob::Scholar:
        return 186;// Succor
      case Common::ClassJob::Astrologian:
        return 3600;// Helios
      default:
        return 0;
    }
  }

  uint16_t getHealAction( Common::ClassJob job )
  {
    switch( job )
    {
      case Common::ClassJob::Astrologian:
        return 3594; // Benefic
      case Common::ClassJob::Scholar:
      case Common::ClassJob::Arcanist:
      case Common::ClassJob::Summoner:
        return 190; // Physick
      default:
        return 120; // Cure
    }
  }

  bool inActionRange( const Entity::Player& member, const Entity::Chara& target, float reach,
                      const CompanionNavigation& navigation )
  {
    return target.isAlive() && target.getTerritoryId() == member.getTerritoryId() &&
           target.getBoundEncounterId() == member.getBoundEncounterId() &&
           Common::Util::distance( member.getPos(), target.getPos() ) <=
                   reach + ( target.isBattleNpc() ? target.getRadius() : 0.f ) &&
           ( &member == &target || navigation.hasLineOfSight( member.getPos(), target.getPos() ) );
  }

  struct HealingTarget {
    Entity::PlayerPtr pAlly;
    int hp = 100;
    uint16_t areaHeal = 0;
  };

  HealingTarget selectHealTarget( const Roster& state, Entity::Player& owner, size_t index )
  {
    HealingTarget result{ owner.getAsPlayer() };
    const auto& member = state.lineup[ index ];
    const auto& companion = state.companions[ index ];
    const auto& pMember = companion.pActor;
    if( state.travel != TravelMode::Follow || std::none_of( member.rules.begin(), member.rules.end(), []( const auto& rule ) {
          return rule.condition >= OfflineRoster::PartyCritical || rule.action == OfflineRoster::HealParty;
        } ) )
      return result;

    const auto spell = getAreaHeal( pMember->getClass() );
    auto pSpell = spell ? getExdData().getRow< Excel::Action >( spell ) : nullptr;
    float radius = 0.f;
    if( pSpell && pSpell->data().Level <= pMember->getLevel() &&
        pMember->getMp() >= Math::CalcStats::calculateMpCost( *pMember, pSpell->data().CostValue ) )
      radius = pSpell->data().EffectRange;
    int wounded = 0;
    auto consider = [ & ]( const Entity::PlayerPtr& pAlly ) {
      const auto hp = getHpPercent( *pAlly );
      if( hp >= 100 || !pAlly->isAlive() || pAlly->getPartyId() != state.party )
        return;
      if( companion.visible && !inActionRange( *pMember, *pAlly, 25.f, *state.pNavigation ) )
        return;
      if( hp < result.hp )
      {
        result.hp = hp;
        result.pAlly = pAlly;
      }
      if( radius && hp < 70 && Common::Util::distance( pMember->getPos(), pAlly->getPos() ) <= radius )
        ++wounded;
    };
    consider( owner.getAsPlayer() );
    for( const auto& ally : state.companions )
    {
      if( ally.visible && ally.pActor )
        consider( ally.pActor );
    }
    if( wounded >= 2 && Common::Util::distance( pMember->getPos(), result.pAlly->getPos() ) <= radius )
    {
      result.areaHeal = spell;
      result.pAlly = pMember;
    }
    return result;
  }

  bool isCombatActor( const Roster& state, Entity::Player& owner, Entity::Chara& actor, bool includeDead = false )
  {
    if( state.travel != TravelMode::Follow || !state.party || state.party != owner.getPartyId() ||
        ( !includeDead && !actor.isAlive() ) || actor.getTerritoryId() != owner.getTerritoryId() ||
        actor.getBoundEncounterId() != owner.getBoundEncounterId() )
      return false;
    if( actor.isBattleNpc() )
      return owner.isInRangeSet( actor.getAsBNpc() ) &&
             ( actor.getAsBNpc()->hateListHasActor( owner.getAsChara() ) ||
               ( owner.getBoundEncounterId() && actor.getAsBNpc()->getSubActorCount() ) );
    if( !OfflineParty::isCompanion( actor.getId() ) )
      return &actor == &owner;
    const auto& companion = state.companions[ actor.getId() - FIRST_COMPANION_ID ];
    return companion.visible && companion.pActor.get() == &actor && companion.pActor->getPartyId() == state.party;
  }

  Entity::PlayerPtr selectRaiseTarget( const Roster& state, Entity::Player& owner, size_t index, uint64_t tickCount )
  {
    const auto& member = state.lineup[ index ];
    const auto& healer = state.companions[ index ];
    auto& caster = *healer.pActor;
    if( !healer.visible || state.travel != TravelMode::Follow || OfflineRoster::effectiveRole( member ) != OfflineRoster::Healer )
      return nullptr;

    const auto spell = Action::Resurrection::getSpell( caster );
    if( !spell || !CompanionCombat::ready( caster, spell, healer.recasts, tickCount ) )
      return nullptr;
    // Resurrection follows the healer's enabled healing rules, including
    // their permission to act between pulls.
    const bool enabled = std::any_of( member.rules.begin(), member.rules.end(), [&]( const auto& rule ) {
      return rule.condition != OfflineRoster::Disabled && ( caster.isInCombat() || rule.outsideCombat ) &&
             ( rule.action == OfflineRoster::Heal || rule.action == OfflineRoster::HealParty );
    } );
    if( !enabled )
      return nullptr;

    const auto eligible = [&]( const Entity::PlayerPtr& pTarget ) {
      if( !pTarget || !Action::Resurrection::canTarget( caster, *pTarget ) ||
          !state.pNavigation->hasLineOfSight( caster.getPos(), pTarget->getPos() ) )
        return false;
      const auto castingRaise = [&]( Entity::Player& player ) {
        auto pCast = player.getCurrentAction();
        return pCast && Action::Resurrection::isSpell( pCast->getId() ) && pCast->getTargetId() == pTarget->getId();
      };
      if( castingRaise( owner ) )
        return false;
      for( const auto& other : state.companions )
      {
        if( other.pActor && ( castingRaise( *other.pActor ) ||
            ( tickCount < other.raisePendingUntil && other.pCastTarget.lock() == pTarget ) ) )
          return false;
      }
      return true;
    };

    if( eligible( owner.getAsPlayer() ) )
      return owner.getAsPlayer();
    for( auto role : { OfflineRoster::Healer, OfflineRoster::Tank, OfflineRoster::Damage } )
    {
      for( size_t i = 0; i < state.companions.size(); ++i )
      {
        const auto& ally = state.companions[ i ];
        if( ally.visible && OfflineRoster::effectiveRole( state.lineup[ i ] ) == role && eligible( ally.pActor ) )
          return ally.pActor;
      }
    }
    return nullptr;
  }

  void enterTerritory( Entity::Player& owner, Roster& state )
  {
    state.pNavigation.reset();
    state.navigationPending = false;
    state.territory = owner.getTerritoryId();
    state.travel = TravelMode::StayOutside;
    for( auto& companion : state.companions )
    {
      companion.detach();
      if( companion.visible && companion.pActor )
        owner.freePlayerSpawnId( companion.pActor->getId() );
      companion.visible = false;
      companion.shield = 0;
    }

    auto& territoryMgr = Common::Service< Manager::TerritoryMgr >::ref();
    const auto type = owner.getTerritoryTypeId();
    auto pZone = territoryMgr.getTerritoryByGuId( state.territory );
    auto pInfo = territoryMgr.getTerritoryDetail( type );
    if( !pZone || !pInfo || territoryMgr.isPrivateTerritory( type ) ||
        territoryMgr.isInternalEstateTerritory( type ) || pZone->getAsQuestBattle() )
      return;

    using Use = Manager::TerritoryMgr::TerritoryIntendedUse;
    const auto use = pInfo->data().IntendedUse;
    if( use == Use::PrivateEventArea || use == Use::MSQEventArea || use == Use::FreeCompanyGarrison ||
        use == Use::BeginnerTutorial || use == Use::ChocoboTutorial )
      return;

    state.navigationPending = true;
    state.travel = TravelMode::Follow;
    if( use != Use::Town )
      return;

    // Capture arrival even when the party is called later. Districts can
    // reference their neighbouring district's main crystal.
    state.travel = TravelMode::WaitInTown;
    state.waitingPoint = owner.getPos();
    auto& cache = Common::Service< InstanceObjectCache >::ref();
    float nearest = std::numeric_limits< float >::max();
    for( const auto& [ id, pCrystal ] : getExdData().getRows< Excel::Aetheryte >() )
    {
      if( pCrystal->data().TerritoryType != type )
        continue;
      for( auto range : pCrystal->data().PopRange )
      {
        if( !range )
          continue;
        auto pArrival = cache.getPopRangeInfo( range );
        if( !pArrival || ( pArrival->m_territoryTypeId && pArrival->m_territoryTypeId != type ) )
          continue;
        if( id == static_cast< uint32_t >( pInfo->data().Aetheryte ) )
        {
          state.waitingPoint = pArrival->m_pos;
          return;
        }
        // When logging into a district without a main plaza, a local
        // aethernet shard provides a stable meeting point.
        const auto distance = Common::Util::distance( owner.getPos(), pArrival->m_pos );
        if( distance < nearest )
        {
          nearest = distance;
          state.waitingPoint = pArrival->m_pos;
        }
      }
    }
  }

  void pruneDeparted( Entity::Player& owner, Roster& state )
  {
    for( auto& companion : state.companions )
    {
      if( !companion.pActor )
        continue;
      if( state.party && companion.pActor->getPartyId() == state.party && owner.getPartyId() == state.party )
        continue;
      companion.detach();
      companion.clearEffects();
      if( companion.visible )
        owner.freePlayerSpawnId( companion.pActor->getId() );
      if( state.pNavigation )
        state.pNavigation->remove( companion.pActor->getId() - FIRST_COMPANION_ID );
      Logger::info( "Companion slot {} dismissed", companion.pActor->getId() - FIRST_COMPANION_ID + 1 );
      // Keep the action timer so dismissing and recalling cannot bypass cooldowns.
      companion.pActor.reset();
      companion.shield = 0;
      companion.visible = false;
    }
    if( owner.getPartyId() != state.party )
      state.party = 0;
  }

  bool isCombat( int job )
  {
    using Common::ClassJob;
    return ( job >= static_cast< int >( ClassJob::Gladiator ) && job <= static_cast< int >( ClassJob::Thaumaturge ) ) ||
           ( job >= static_cast< int >( ClassJob::Paladin ) && job <= static_cast< int >( ClassJob::Astrologian ) );
  }

  void persist( const std::string& path, const std::string& text )
  {
    auto tmp = path + ".tmp";
    std::ofstream out( tmp );
    out << text << '\n';
    out.close();
    std::error_code ec;
    if( out )
      fs::rename( tmp, path, ec );
    if( !out || ec )
      Logger::error( "Could not save companion file {}", path );
  }
}// namespace

void OfflineParty::prepareGear()
{
  if( !enabled )
    return;
  auto path = partyFolder + "equipment-33.tsv";
  std::error_code ec;
  if( !fs::exists( path, ec ) )
    CompanionGear::exportCatalogue( path );
}

void OfflineParty::updateGear( Entity::Player& owner, std::size_t slotIndex )
{
  auto& state = rosters.at( owner.getCharacterId() );
  auto& companion = state.companions[ slotIndex ];
  auto& member = *companion.pActor;
  refreshStats( member, companion.gear, false );
  if( companion.visible && member.getTerritoryId() == owner.getTerritoryId() )
  {
    getWorldServer().queueForPlayer( owner.getCharacterId(), std::make_shared< ModelEquipPacket >( member ) );
    getWorldServer().queueForPlayer( owner.getCharacterId(), std::make_shared< HudParamPacket >( member ) );
  }
  if( auto pParty = getPartyMgr().getParty( state.party ) )
    getPartyMgr().sendPartyUpdate( *pParty );
}

bool OfflineParty::isCompanion( uint32_t id )
{
  return enabled && id >= FIRST_COMPANION_ID && id < FIRST_COMPANION_ID + OfflineRoster::suggestions.size();
}

Entity::PlayerPtr OfflineParty::find( uint32_t id )
{
  if( !isCompanion( id ) )
    return nullptr;
  for( const auto& entry : rosters )
  {
    for( const auto& companion : entry.second.companions )
    {
      if( companion.pActor && companion.pActor->getId() == id )
        return companion.pActor;
    }
  }

  return nullptr;
}

// Companions have no territory cell. Only extend action snapshots, leaving normal
// spawn, proximity aggro and network session lists untouched.
std::set< Entity::GameObjectPtr > OfflineParty::getActionTargets( Entity::Chara& source, bool includeSelf, bool includeDead )
{
  auto targets = source.getInRangeActors( includeSelf );
  if( !enabled )
    return targets;

  for( const auto& [ id, state ] : rosters )
  {
    auto pOwner = state.pOwner.lock();
    if( !pOwner || !isCombatActor( state, *pOwner, source ) )
      continue;

    if( isCompanion( source.getId() ) )
    {
      targets.insert( pOwner );
      for( const auto& pMob : pOwner->m_inRangeBNpc )
      {
        if( !pMob->hasFlag( Entity::Untargetable ) && pMob->hateListHasActor( pOwner->getAsChara() ) &&
            isCombatActor( state, *pOwner, *pMob ) && source.canInteractWithFate( *pMob ) )
          targets.insert( pMob );
      }
    }

    for( const auto& companion : state.companions )
    {
      auto pMember = companion.pActor;
      if( pMember && ( includeSelf || pMember.get() != &source ) &&
          isCombatActor( state, *pOwner, *pMember, includeDead ) )
        targets.insert( pMember );
    }
  }
  return targets;
}

bool OfflineParty::canResolveAction( Entity::Chara& source, Entity::Chara& target, bool includeDead )
{
  if( !source.canInteractWithFate( target ) )
    return false;
  if( !isCompanion( source.getId() ) && !isCompanion( target.getId() ) )
    return true;

  // A queued hit can outlive dismissal, a zone change or a new actor in the same slot.
  for( const auto& [ id, state ] : rosters )
  {
    auto pOwner = state.pOwner.lock();
    if( pOwner && isCombatActor( state, *pOwner, source ) && isCombatActor( state, *pOwner, target, includeDead ) )
      return true;
  }
  return false;
}

void OfflineParty::refreshStats( Entity::Player& member, CompanionGear& gear, bool restore )
{
  gear.equip( member );
  member.m_storageMap[ Common::GearSet0 ] = gear.getEquipped();
  member.m_storageMap[ Common::Bag0 ] = gear.getBag();
  std::memset( member.m_modelEquip, 0, sizeof( member.m_modelEquip ) );
  member.m_modelMainWeapon = 0;
  member.m_modelSubWeapon = 0;
  for( const auto& [ slot, pItem ] : gear.getEquipped()->getItemMap() )
    member.updateModels( static_cast< Common::GearSetSlot >( slot ), *pItem );
  member.calculateStats();
  member.calculateItemLevel();
  if( restore && member.getStatus() != Common::ActorStatus::Dead )
  {
    member.resetHp();
    member.resetMp();
  }
}

void OfflineParty::syncLevels( Entity::Player& owner )
{
  if( !enabled || !owner.getPartyId() )
    return;
  auto it = rosters.find( owner.getCharacterId() );
  if( it == rosters.end() || it->second.party != owner.getPartyId() )
    return;

  auto& state = it->second;
  state.levelCap = owner.getEffectiveLevel();
  bool changed = false;
  for( auto& companion : state.companions )
  {
    auto pMember = companion.pActor;
    if( !pMember || pMember->getPartyId() != state.party )
      continue;

    pMember->setFateId( owner.getFateId() );
    const auto level = std::min( companion.earnedLevel, state.levelCap );
    const auto previous = pMember->getLevel();
    if( previous == level )
      continue;

    if( level < previous )
      companion.shield = 0;
    pMember->setLevel( level );
    refreshStats( *pMember, companion.gear );
    if( companion.visible && pMember->getTerritoryId() == owner.getTerritoryId() )
    {
      getWorldServer().queueForPlayer( owner.getCharacterId(), std::make_shared< ModelEquipPacket >( *pMember ) );
      getWorldServer().queueForPlayer( owner.getCharacterId(), std::make_shared< HudParamPacket >( *pMember ) );
    }
    changed = true;
  }

  if( changed )
  {
    if( auto pParty = getPartyMgr().getParty( state.party ) )
      getPartyMgr().sendPartyUpdate( *pParty );
  }
}

uint32_t OfflineParty::absorb( Entity::Player& owner, uint32_t damage )
{
  if( !enabled || !owner.getPartyId() )
    return damage;
  auto it = rosters.find( owner.getCharacterId() );
  if( it == rosters.end() || it->second.party != owner.getPartyId() )
    return damage;
  for( auto& companion : it->second.companions )
  {
    if( !companion.shield || !companion.visible || !companion.pActor ||
        companion.pActor->getPartyId() != owner.getPartyId() ||
        companion.pActor->getTerritoryId() != owner.getTerritoryId() ||
        companion.shieldUntil < Common::Util::getTimeMs() )
      continue;
    auto amount = std::min( companion.shield, damage );
    companion.shield = 0;
    return damage - amount;
  }
  return damage;
}

bool OfflineParty::summon( Entity::Player& owner, std::size_t slotIndex )
{
  auto& state = rosters.at( owner.getCharacterId() );
  const auto& member = state.lineup.at( slotIndex );
  const int jobId = member.job;
  if( !state.unlocked.count( jobId ) || find( FIRST_COMPANION_ID + slotIndex ) )
    return false;
  if( owner.getPartyId() )
  {
    auto pParty = getPartyMgr().getParty( owner.getPartyId() );
    if( !pParty || state.party != owner.getPartyId() || pParty->LeaderId != owner.getId() )
      return false;
  }
  auto& companion = state.companions[ slotIndex ];
  auto path = partyFolder + std::to_string( owner.getCharacterId() ) + "-" + std::to_string( slotIndex ) + ".gear";
  if( !companion.gear.load( path, owner.getCharacterId(), slotIndex ) )
  {
    Logger::error( "Cannot read companion inventory {}", path );
    Network::Util::Packet::sendChat( owner, Common::ChatType::SystemMessage, "Cannot load gear for " + member.name + "." );
    return false;
  }
  auto pMember = Entity::make_Player();
  pMember->setId( FIRST_COMPANION_ID + slotIndex );
  pMember->m_characterId = 0x7fff000000000001ULL + slotIndex;
  companion.pActor = pMember;
  companion.path.clear();
  configureMember( owner, slotIndex );
  getPartyMgr().onJoin( *pMember, owner );
  if( !pMember->getPartyId() )
  {
    companion.pActor.reset();
    return false;
  }
  state.party = owner.getPartyId();
  return true;
}

void OfflineParty::configureMember( Entity::Player& owner, std::size_t slotIndex )
{
  auto& state = rosters.at( owner.getCharacterId() );
  const auto& member = state.lineup.at( slotIndex );
  const int jobId = member.job;
  auto& companion = state.companions[ slotIndex ];
  auto pMember = companion.pActor;
  companion.detach();
  if( companion.visible )
  {
    owner.freePlayerSpawnId( pMember->getId() );
    companion.visible = false;
  }

  // Keep the live actor, navigation and cooldowns. Only a job change needs a different save.
  auto path = partyFolder + std::to_string( owner.getCharacterId() ) + "-" + std::to_string( slotIndex ) + "-" +
              std::to_string( jobId ) + ".progress";
  if( companion.path != path )
  {
    companion.clearEffects();
    companion.path = path;
    companion.shield = 0;
    int level = 1;
    uint32_t exp = 0;
    if( !( std::ifstream( path ) >> level >> exp ) || level < 1 || level > Common::MAX_PLAYER_LEVEL )
    {
      level = 1;
      exp = 0;
    }
    pMember->setClassJob( static_cast< Common::ClassJob >( jobId ) );
    companion.earnedLevel = static_cast< uint8_t >( level );
    pMember->setCurrentExp( exp );
  }
  std::strcpy( pMember->m_name, member.name.c_str() );

  // Use the first clan and basic face, hair and tail for each 3.3 race.
  auto& look = pMember->m_customize;
  std::memset( look, 0, sizeof( look ) );
  look[ Common::CharaLook::Race ] = member.race;
  look[ Common::CharaLook::Tribe ] = 2 * member.race - 1;
  look[ Common::CharaLook::Gender ] = slotIndex % 2;
  look[ Common::CharaLook::ModelType ] = 1;
  look[ Common::CharaLook::Height ] = 50;
  look[ Common::CharaLook::FaceType ] = 1;
  look[ Common::CharaLook::HairStyle ] = 1;
  look[ Common::CharaLook::SkinColor ] = ( slotIndex + 1 ) * 9;
  look[ Common::CharaLook::HairColor ] = 12 + slotIndex * 7;
  look[ Common::CharaLook::RaceFeatureSize ] = 50;
  look[ Common::CharaLook::RaceFeatureType ] = 1;

  pMember->setLevel( std::min( companion.earnedLevel, owner.getEffectiveLevel() ) );
  refreshStats( *pMember, companion.gear );
  pMember->m_tp = 1000;
  pMember->setConnected( true );
  pMember->setLoadingComplete( true );
  if( state.travel != TravelMode::StayOutside )
  {
    pMember->setTerritoryId( owner.getTerritoryId() );
    pMember->setTerritoryTypeId( owner.getTerritoryTypeId() );
  }
}

bool OfflineParty::dismissByName( Entity::Player& owner, const std::string& name )
{
  auto it = rosters.find( owner.getCharacterId() );
  if( it == rosters.end() || !owner.getPartyId() || owner.getPartyId() != it->second.party )
    return false;
  auto pParty = getPartyMgr().getParty( owner.getPartyId() );
  if( !pParty || pParty->LeaderId != owner.getId() )
    return false;
  for( const auto& companion : it->second.companions )
  {
    auto pMember = companion.pActor;
    if( !pMember || pMember->getPartyId() != owner.getPartyId() || pMember->getName() != name )
      continue;
    getPartyMgr().onKick( *pMember, owner );
    pruneDeparted( owner, it->second );
    return true;
  }
  return false;
}

bool OfflineParty::handleCommand( Entity::Player& owner, const std::string& message )
{
  if( !enabled || message.empty() || message.front() != '!' )
    return false;

  std::istringstream input( OfflineRoster::key( message ) );
  std::string prefix;
  std::string verb;
  std::string target;
  input >> prefix;
  if( prefix == "!conditions" )
  {
    std::string active;
    for( uint8_t i = 0; i < static_cast< uint8_t >( Common::PlayerCondition::Count ); ++i )
    {
      if( owner.hasCondition( static_cast< Common::PlayerCondition >( i ) ) )
        active += " " + std::to_string( i );
    }
    Logger::info( "[Conditions] {} flags [{} ] combat={} casting={} occupied={} cutscene={} duty={} events={}",
                  owner.getName(), active, owner.isInCombat(), owner.hasCondition( Common::PlayerCondition::Casting ),
                  owner.isOccupiedByEvent(), owner.isInCutscene(), owner.hasCondition( Common::PlayerCondition::BoundByDuty ),
                  owner.getEventCount() );
    return true;
  }
  if( prefix == "!fate" && OfflineRoster::key( message ) == "!fate interact" )
  {
    auto pZone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByGuId( owner.getTerritoryId() );
    if( pZone && pZone->getFateMgr() && owner.isLoadingComplete() && !owner.getEventCount() )
      pZone->getFateMgr()->interact( owner );
    return true;
  }
  if( prefix != "!vparty" )
    return false;
  input >> verb;
  std::getline( input >> std::ws, target );
  target.erase( target.find_last_not_of( " \t\r\n" ) + 1 );

  auto reply = [ & ]( const std::string& text ) {
    Logger::info( "Companion command !vparty {} - {}", verb, text );
    Network::Util::Packet::sendChat( owner, Common::ChatType::SystemMessage, text );
  };
  auto it = rosters.find( owner.getCharacterId() );
  if( !owner.isConnected() || !owner.isLoadingComplete() || it == rosters.end() || !it->second.loaded )
  {
    reply( "Wait for the area to finish loading." );
    return true;
  }
  auto& state = it->second;
  pruneDeparted( owner, state );
  refreshLineup( owner );
  if( verb == "raise" )
  {
    if( !Action::Resurrection::accept( owner ) )
      reply( "No resurrection offer is available." );
    return true;
  }
  if( verb == "gear" || verb == "bag" || verb == "equip" )
  {
    std::istringstream options( target );
    size_t slot = 0;
    if( !( options >> slot ) || !slot || slot > state.companions.size() || !state.companions[ slot - 1 ].pActor )
    {
      reply( "Choose a called companion by slot. Use !vparty list to see your party." );
      return true;
    }
    auto& companion = state.companions[ slot - 1 ];
    auto& member = *companion.pActor;
    uint32_t page = 1;
    std::string option;
    std::string ring;
    std::string extra;
    options >> option >> ring >> extra;
    std::istringstream value( option );
    if( verb == "equip" )
    {
      uint32_t number = 0;
      if( ( option != "auto" && ( !( value >> number ) || !value.eof() || !number ) ) ||
          ( !ring.empty() && ( ring != "2" || !number ) ) || !extra.empty() )
      {
        reply( "Use !vparty equip <slot> <item number or auto>. Add 2 for the second ring." );
        return true;
      }
      if( owner.isInCombat() || member.isInCombat() || member.hasAction() )
      {
        reply( "Wait for combat and casting to finish before changing gear." );
        return true;
      }
      if( !companion.gear.select( member, number, !ring.empty() ) )
      {
        reply( "That item is unavailable for this job, level or slot." );
        return true;
      }
      updateGear( owner, slot - 1 );
      reply( number ? "Item equipped for this job." : "Automatic upgrades restored for this job." );
      return true;
    }
    if( !option.empty() && ( verb != "bag" || !( value >> page ) || !value.eof() || !ring.empty() ) )
    {
      reply( "Use !vparty gear <slot> or !vparty bag <slot> [page]." );
      return true;
    }
    for( const auto& line : companion.gear.describe( member, verb == "bag", page ) )
      reply( line );
    return true;
  }
  if( verb.empty() || verb == "list" || verb == "help" )
  {
    reply( "Use !vparty call or !vparty dismiss. Add a slot or full name for one companion." );
    reply( "Gear commands are !vparty gear <slot>, !vparty bag <slot> [page] and !vparty equip <slot> <number or auto>." );
    bool any = false;
    for( size_t i = 0; i < state.lineup.size(); ++i )
    {
      const auto& member = state.lineup[ i ];
      if( !member.job )
        continue;
      any = true;
      const auto& companion = state.companions[ i ];
      const auto& pMember = companion.pActor;
      std::string status = state.unlocked.count( member.job ) ? "Reserve" : "Job locked";
      if( pMember )
      {
        status = ( state.travel == TravelMode::Follow && companion.visible ? "Active, Lv. " : "Waiting, Lv. " ) +
                 std::to_string( pMember->getLevel() );
        if( companion.earnedLevel > pMember->getLevel() )
          status += " (synced from " + std::to_string( companion.earnedLevel ) + ")";
      }
      reply( std::to_string( i + 1 ) + ". " + member.name + " - " + status );
    }
    if( !any )
      reply( "Create companions on the launcher's Party page first." );
    return true;
  }
  if( verb != "call" && verb != "dismiss" )
  {
    reply( "Use !vparty list, !vparty call or !vparty dismiss." );
    return true;
  }

  const bool call = verb == "call";
  if( call && owner.getPartyId() && owner.getPartyId() != state.party )
  {
    reply( "Leave your current party before calling companions." );
    return true;
  }

  const bool all = target.empty() || target == "all";
  if( !call && all && state.party )
  {
    // Disband once for a companion-only party. Never disband another player's party.
    auto pParty = getPartyMgr().getParty( state.party );
    const auto active = std::count_if( state.companions.begin(), state.companions.end(),
                                       []( const Companion& companion ) { return companion.pActor != nullptr; } );
    if( pParty && pParty->LeaderId == owner.getId() && active > 0 && active + 1 == pParty->PartyCount )
    {
      getPartyMgr().onDisband( owner );
      pruneDeparted( owner, state );
      reply( "Dismissed all companions." );
      return true;
    }
  }

  int changed = 0;
  int matched = 0;
  int locked = 0;
  std::string name;
  for( size_t i = 0; i < state.lineup.size(); ++i )
  {
    const auto& member = state.lineup[ i ];
    if( !member.job )
      continue;
    auto slot = std::to_string( i + 1 );
    if( !all && target != slot && target != "0" + slot && target != OfflineRoster::key( member.name ) )
      continue;
    ++matched;
    name = member.name;
    if( call && !state.unlocked.count( member.job ) )
    {
      ++locked;
      continue;
    }
    if( call == ( state.companions[ i ].pActor != nullptr ) )
      continue;
    if( call ? summon( owner, i ) : dismissByName( owner, name ) )
      ++changed;
    else
      reply( "Could not change party membership for " + name + "." );
  }
  if( !matched )
    reply( all ? "Create companions on the launcher's Party page first."
               : "No matching companion. Use !vparty list to check names and slots." );
  else if( changed )
  {
    std::string who = all ? std::to_string( changed ) + ( changed == 1 ? " companion" : " companions" ) : name;
    reply( ( call ? "Called " : "Dismissed " ) + who + "." );
  }
  else if( !locked )
    reply( "No change. Use !vparty list to see the current lineup." );
  if( locked )
    reply( all ? "Skipped companions with locked jobs." : name + "'s job is locked." );
  return true;
}

void OfflineParty::refreshLineup( Entity::Player& owner )
{
  auto& state = rosters.at( owner.getCharacterId() );
  const auto path = partyFolder + std::to_string( owner.getCharacterId() ) + ".party";
  std::error_code ec;
  const auto modified = fs::last_write_time( path, ec );
  if( ec )
  {
    if( ec == std::errc::no_such_file_or_directory )
      state.loaded = true;
    return;
  }
  if( state.loaded && modified == state.lineupTime )
    return;

  std::ifstream input( path );
  if( !input )
    return;
  auto lineup = OfflineRoster::read( input );
  if( input.bad() || ( state.loaded && input.fail() ) )
    return;

  std::set< std::string > usedNames{ OfflineRoster::key( owner.getName() ) };
  for( auto& member : lineup )
  {
    if( !isCombat( member.job ) || !usedNames.insert( OfflineRoster::key( member.name ) ).second )
      member = {};
  }

  const auto previous = state.lineup;
  state.lineup = lineup;
  state.lineupTime = modified;
  state.loaded = true;
  bool changed = false;
  for( size_t i = 0; i < lineup.size(); ++i )
  {
    const auto& before = previous[ i ];
    const auto& member = lineup[ i ];
    auto pMember = state.companions[ i ].pActor;
    // A chat command can override the saved active flag until the launcher changes it.
    const bool membershipChanged = before.active != member.active || !before.job;
    if( pMember && ( !member.job || ( membershipChanged && !member.active ) ||
                     ( before.job != member.job && !state.unlocked.count( member.job ) ) ) )
    {
      dismissByName( owner, pMember->getName() );
    }
    else if( !pMember && membershipChanged && member.active )
    {
      summon( owner, i );
    }
    else if( pMember && ( before.job != member.job || before.race != member.race || before.name != member.name ) )
    {
      configureMember( owner, i );
      changed = true;
    }
  }
  if( changed )
  {
    if( auto pParty = getPartyMgr().getParty( state.party ) )
      getPartyMgr().sendPartyUpdate( *pParty );
  }
}

void OfflineParty::update( Entity::Player& owner, uint64_t tickCount )
{
  if( !enabled || !owner.isConnected() || !owner.isLoadingComplete() )
    return;

  auto& state = rosters[ owner.getCharacterId() ];
  state.pOwner = owner.getAsPlayer();
  if( tickCount < state.nextUpdate )
    return;

  state.nextUpdate = tickCount + 100;
  const bool pending = !owner.isAlive() && owner.hasStatusEffect( Action::Resurrection::PendingRaise );
  if( pending && !state.raiseOffered )
    Network::Util::Packet::sendChat( owner, Common::ChatType::SystemMessage,
                                     "Resurrection offered. Use !vparty raise to accept." );
  state.raiseOffered = pending;
  if( state.territory != owner.getTerritoryId() )
    enterTerritory( owner, state );
  if( state.lastJob != static_cast< int >( owner.getClass() ) || tickCount >= state.nextUnlockCheck )
  {
    state.nextUnlockCheck = tickCount + 2000;
    state.lastJob = static_cast< int >( owner.getClass() );
    std::set< int > unlocked;
    std::set< uint32_t > inventory;
    for( const auto& pair : owner.m_storageMap )
    {
      if( !pair.second ||
          ( pair.first > Common::Bag3 && pair.first != Common::GearSet0 && pair.first != Common::ArmorySoulCrystal ) )
        continue;
      for( uint16_t slot = 0; slot < pair.second->getMaxSize(); ++slot )
      {
        if( auto item = pair.second->getItem( slot ) )
          inventory.insert( item->getId() );
      }
    }
    std::string list;
    for( int id = 1; id <= static_cast< int >( Common::ClassJob::Astrologian ); ++id )
    {
      if( !isCombat( id ) )
        continue;
      auto job = getExdData().getRow< Excel::ClassJob >( id );
      if( !job )
        continue;
      const auto& info = job->data();
      if( info.WorkIndex < 0 || info.WorkIndex >= Common::ARRSIZE_CLASSJOB )
        continue;
      if( !OfflineRoster::starter( id ) && id != state.lastJob &&
          ( !owner.m_classArray[ info.WorkIndex ] ||
            ( info.JobCrystalItemId && !inventory.count( info.JobCrystalItemId ) ) ) )
        continue;
      unlocked.insert( id );
      list += std::to_string( id ) + " ";
    }
    if( state.unlocked != unlocked )
    {
      state.unlocked = std::move( unlocked );
      persist( partyFolder + std::to_string( owner.getCharacterId() ) + ".jobs", list );
    }
  }

  pruneDeparted( owner, state );
  if( tickCount >= state.nextRosterCheck )
  {
    state.nextRosterCheck = tickCount + 500;
    refreshLineup( owner );
    if( !owner.isInCombat() )
    {
      for( size_t i = 0; i < state.companions.size(); ++i )
      {
        auto& companion = state.companions[ i ];
        auto pActor = companion.pActor;
        if( pActor && !pActor->isInCombat() && !pActor->hasAction() &&
            companion.gear.reloadChoices( static_cast< int >( pActor->getClass() ) ) )
          updateGear( owner, i );
      }
    }
  }

  if( !state.party )
    return;

  // Direct level changes, including GM commands, can bypass player events.
  if( state.levelCap != owner.getEffectiveLevel() )
    syncLevels( owner );

  if( state.navigationPending )
  {
    state.navigationPending = false;
    auto pZone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByGuId( state.territory );
    if( pZone && pZone->getNaviProvider() )
      state.pNavigation = std::make_unique< CompanionNavigation >( pZone->getNaviProvider() );
    else
      Manager::PlayerMgr::sendDebug( owner,
                                     "No navigation data here. Companions will wait until the next mapped area." );
  }

  if( !state.pNavigation )
    return;

  // An event can start between two combat decisions, including mid-cast.
  if( owner.isOccupiedByEvent() || owner.hasCondition( Common::PlayerCondition::BetweenAreas ) )
  {
    for( size_t i = 0; i < state.companions.size(); ++i )
    {
      auto& companion = state.companions[ i ];
      if( !companion.pActor )
        continue;
      state.pNavigation->stop( i );
      companion.cancelCast();
      companion.pActor->setAutoattack( false );
      companion.pActor->update( tickCount );
    }
    return;
  }

  const bool waiting = state.travel == TravelMode::WaitInTown;
  const auto anchor = waiting ? state.waitingPoint : owner.getPos();
  Entity::BNpcPtr pEnemy;
  std::vector< CompanionNavigation::Obstacle > obstacles;
  size_t engaged = 0;
  std::vector< std::weak_ptr< Action::Action > > hazards;
  const auto considerCast = [&]( const Action::ActionPtr& pAction ) {
    if( pAction && pAction->isAreaAttack() )
      hazards.emplace_back( pAction );
  };
  obstacles.reserve( owner.m_inRangeBNpc.size() );
  for( const auto& pMob : owner.m_inRangeBNpc )
  {
    if( !pMob || !pMob->isAlive() || pMob->getTerritoryId() != owner.getTerritoryId() )
      continue;
    obstacles.push_back( { pMob->getPos(), pMob->getRadius() } );
    if( !waiting && isCombatActor( state, owner, *pMob ) && owner.canInteractWithFate( *pMob ) )
    {
      if( !pMob->hasFlag( Entity::Untargetable ) && pMob->hateListHasActor( owner.getAsChara() ) )
        ++engaged;
      considerCast( pMob->getCurrentAction() );
      for( const auto& subActor : pMob->getSubActors() )
        considerCast( subActor.pAction );
    }
    if( !waiting && owner.isInCombat() && !pMob->hasFlag( Entity::Untargetable ) && pMob->getId() == owner.getTargetId() &&
        pMob->hateListHasActor( owner.getAsChara() ) &&
        Common::Util::distance( owner.getPos(), pMob->getPos() ) < 25.f + pMob->getRadius() )
      pEnemy = pMob;
  }
  state.pNavigation->update( tickCount, std::move( obstacles ), std::move( hazards ) );

  bool refresh = false;
  for( size_t i = 0; i < state.companions.size(); ++i )
  {
    auto& companion = state.companions[ i ];
    auto pMember = companion.pActor;
    if( !pMember )
      continue;

    if( !pMember->isAlive() )
    {
      state.pNavigation->stop( i );
      companion.leaveCombat();
      continue;
    }
    if( pMember->getBoundEncounterId() != owner.getBoundEncounterId() )
      companion.leaveCombat();
    else if( !pMember->getActorIdToHateSlotMap().empty() )
    {
      // One enemy can reset while the leader is still fighting the rest of the pack.
      for( const auto& pHated : pMember->getHateList() )
      {
        if( pHated && pHated->isBattleNpc() && ( !owner.isAlive() || !isCombatActor( state, owner, *pHated ) ) )
          pHated->getAsBNpc()->deaggro( pMember );
      }
    }

    const auto job = pMember->getClass();
    const auto& member = state.lineup[ i ];
    const auto attackReach = std::min( 25.f, OfflineRoster::attackReach( member.job ) );
    // Virtual players share their owner's combat state while following. Support
    // gambits can run without an enemy target, including between pulls.
    const bool fighting = !waiting && owner.isAlive() && owner.isInCombat() && pMember->isAlive();
    if( fighting && !pMember->isInCombat() )
      pMember->setCondition( Common::PlayerCondition::InCombat );
    else if( !fighting && pMember->isInCombat() )
      pMember->removeCondition( Common::PlayerCondition::InCombat );
    const bool hasEnemy = fighting && pEnemy && pEnemy->isAlive();
    pMember->setFateId( owner.getFateId() );
    pMember->setBoundEncounterId( owner.getBoundEncounterId() );
    const auto hp = pMember->getHp();
    const auto mp = pMember->getMp();
    const auto tp = pMember->getTp();
    const bool evading = companion.visible && state.pNavigation->planEscape( i, pMember->getPos() );
    auto pCast = pMember->getCurrentAction();
    if( pCast )
    {
      // Keep the original target through the cast, even if the leader changes selection.
      auto pTarget = companion.pCastTarget.lock();
      bool valid = !evading && pTarget != nullptr;
      if( valid && Action::Resurrection::isSpell( pCast->getId() ) )
      {
        valid = Action::Resurrection::canTarget( *pMember, *pTarget ) &&
                state.pNavigation->hasLineOfSight( pMember->getPos(), pTarget->getPos() );
      }
      else if( valid )
      {
        valid = owner.isAlive() && ( !companion.combatCast || fighting ) &&
                canResolveAction( *pMember, *pTarget ) &&
                inActionRange( *pMember, *pTarget, pTarget->isPlayer() ? 25.f : attackReach, *state.pNavigation );
      }
      if( !valid )
        companion.cancelCast();
    }

    pMember->update( tickCount );
    if( companion.visible && ( pMember->getHp() != hp || pMember->getMp() != mp || pMember->getTp() != tp ) )
      getWorldServer().queueForPlayer( owner.getCharacterId(), std::make_shared< HudParamPacket >( *pMember ) );
    if( pMember->hasAction() )
      continue;
    if( pCast )
    {
      if( !pCast->isInterrupted() )
      {
        if( pCast->getId() == stoneskin )
        {
          companion.shield = pMember->getStatValue( Common::BaseParam::Vitality ) / 2 + pMember->getLevel();
          companion.shieldUntil = tickCount + 5000;
          companion.nextGuard = tickCount + 10000;
        }
        // Wait for the normal action integrity task before making another decision.
        companion.nextAction = tickCount + 300;
        if( Action::Resurrection::isSpell( pCast->getId() ) )
          companion.raisePendingUntil = tickCount + 500;
      }
    }
    const auto heal = selectHealTarget( state, owner, i );
    auto action = OfflineRoster::decide( member, getHpPercent( owner ), hasEnemy ? getHpPercent( *pEnemy ) : 100,
                                         tickCount >= companion.nextGuard, pMember->isInCombat(), hasEnemy, heal.hp );
    if( action == OfflineRoster::Heal || action == OfflineRoster::HealParty )
    {
      const auto pSpell = getExdData().getRow< Excel::Action >( getHealAction( job ) );
      if( !pSpell || pSpell->data().Level > pMember->getLevel() )
        action = hasEnemy ? OfflineRoster::Attack : OfflineRoster::Wait;
    }
    auto pFallen = !evading && heal.hp >= 35 ? selectRaiseTarget( state, owner, i, tickCount ) : nullptr;
    const bool automatic = !pFallen && action == OfflineRoster::AutoAttackPartyTarget;
    const bool attacking = !pFallen && hasEnemy && ( automatic || action == OfflineRoster::Attack );
    pMember->setAutoattack( automatic && !evading );
    const bool healing = action == OfflineRoster::HealParty || action == OfflineRoster::Heal;
    const bool support = pFallen || healing || action == OfflineRoster::Guard;
    auto pAlly = pFallen ? pFallen : action == OfflineRoster::HealParty ? heal.pAlly : owner.getAsPlayer();
    const bool approachLeader = support && companion.visible && pAlly != pMember &&
                                !inActionRange( *pMember, *pAlly, 25.f, *state.pNavigation );
    const bool trackEnemy = hasEnemy && !approachLeader;
    const bool tanking = trackEnemy && OfflineRoster::effectiveRole( member ) == OfflineRoster::Tank &&
                         pEnemy->hateListGetHighest() == pMember && !pEnemy->hasAction();
    const auto focus = trackEnemy ? pEnemy->getPos() : anchor;
    const auto range = trackEnemy ? std::min( OfflineRoster::targetDistance( member ), attackReach - 0.5f ) : 0.f;
    Common::Vector3 dest{};
    if( !state.pNavigation->step( i, tickCount, anchor, focus, range, dest, member.distance,
                                  trackEnemy ? pEnemy->getRadius() : 0.f, tanking ) )
    {
      if( companion.visible )
      {
        companion.detach();
        owner.freePlayerSpawnId( pMember->getId() );
        companion.visible = false;
      }
      continue;
    }

    const bool spawning = !companion.visible;
    if( spawning )
    {
      pMember->setTerritoryId( owner.getTerritoryId() );
      pMember->setTerritoryTypeId( owner.getTerritoryTypeId() );
      pMember->Chara::setPos( dest, false );
      pMember->setRot( owner.getRot() );
      auto pSpawn = std::make_shared< PlayerSpawnPacket >( *pMember, owner );
      if( !owner.isActorSpawnIdValid( pSpawn->data().Index ) )
        continue;
      getWorldServer().queueForPlayer( owner.getCharacterId(), pSpawn );
      Logger::info( "Companion slot {} spawn queued in territory {}", i + 1, state.territory );
      // Keep the owner subscribed to deferred hits, status changes and death packets.
      pMember->m_inRangePlayers.insert( owner.getAsPlayer() );
      companion.visible = true;
      refresh = true;
    }
    else if( Common::Util::distance( pMember->getPos(), dest ) > 0.08f ||
             std::abs( pMember->getPos().y - dest.y ) > 0.03f )
    {
      auto pMove = moveCompanion( *pMember, dest, state.pNavigation->getSpeed( i ) );
      getWorldServer().queueForPlayer( owner.getCharacterId(), pMove );
    }

    const auto stance = fighting ? Common::Stance::Active : Common::Stance::Passive;
    if( pMember->getStance() != stance || ( spawning && fighting ) )
    {
      pMember->setStance( stance );
      Network::Util::Packet::sendActorControl( owner, pMember->getId(), Network::ActorControl::ToggleWeapon, stance, 1 );
      Network::Util::Packet::sendActorControl( owner, pMember->getId(), Network::ActorControl::SetBattle, fighting );
    }
    const auto targetId = attacking ? pEnemy->getId() : support ? pAlly->getId()
                                                                : Common::INVALID_GAME_OBJECT_ID64;
    if( targetId != pMember->getTargetId() || ( spawning && attacking ) )
    {
      pMember->setTargetId( targetId );
      Network::Util::Packet::sendActorControlTarget( owner, pMember->getId(), Network::ActorControl::SetTarget,
                                                     0, 0, 0, 0, targetId );
    }

    if( waiting || evading || !pMember->isAlive() ||
        ( !pFallen && ( !owner.isAlive() || action == OfflineRoster::Wait ) ) )
      continue;
    auto pTarget = attacking ? pEnemy->getAsChara() : pAlly->getAsChara();
    const auto reach = attacking ? attackReach : 25.f;
    if( !pFallen && pTarget != pMember && !inActionRange( *pMember, *pTarget, reach, *state.pNavigation ) )
      continue;
    auto pWeapon = pMember->getEquippedWeapon();
    if( !pWeapon )
      continue;

    if( pTarget != pMember )
    {
      const auto delta = pTarget->getPos() - pMember->getPos();
      pMember->setRot( std::atan2( delta.x, delta.z ) );
    }
    auto& actionMgr = Common::Service< Manager::ActionMgr >::ref();
    if( automatic && !OfflineRoster::isCaster( member.job ) && tickCount >= companion.nextSwing )
    {
      actionMgr.handleTargetedAction( *pMember, OfflineRoster::isRanged( member.job ) ? 8 : 7, targetId, 0 );
      companion.nextSwing = tickCount + pWeapon->getDelay();
    }
    if( tickCount < companion.nextAction )
      continue;

    uint64_t actionTarget = targetId;
    uint16_t actionId = stoneskin;
    if( pFallen )
      actionId = Action::Resurrection::getSpell( *pMember );
    else if( attacking )
    {
      actionId = engaged >= 3 ? CompanionCombat::selectAreaAttack( *pMember, *pEnemy, companion.recasts,
                                                                  tickCount, actionTarget ) : 0;
      if( !actionId )
        actionId = CompanionCombat::selectAttack( *pMember, *pEnemy, companion.recasts, tickCount );
    }
    else if( healing )
    {
      actionId = getHealAction( job );
      if( action == OfflineRoster::HealParty && heal.areaHeal )
        actionId = heal.areaHeal;
      else if( getHpPercent( *pAlly ) < 35 )
      {
        if( ( job == Common::ClassJob::Conjurer || job == Common::ClassJob::Whitemage ) &&
            CompanionCombat::ready( *pMember, 135, companion.recasts, tickCount ) )
          actionId = 135;// Cure II
        else if( job == Common::ClassJob::Astrologian && CompanionCombat::ready( *pMember, 3610, companion.recasts, tickCount ) )
          actionId = 3610;// Benefic II
      }
    }
    if( !actionId )
      continue;
    auto pData = getExdData().getRow< Excel::Action >( actionId );
    if( !pData || tickCount < companion.recasts[ pData->data().RecastGroup ] ||
        ( healing && !pFallen && !CompanionCombat::ready( *pMember, actionId, companion.recasts, tickCount ) ) )
      continue;
    const auto& data = pData->data();
    if( !pFallen && action == OfflineRoster::Guard )
    {
      auto pGuard = std::make_shared< GuardAction >( pMember, owner.getAsPlayer() );
      if( pGuard->init() && pGuard->preCheck() )
      {
        pMember->setCurrentAction( pGuard );
        pGuard->start();
      }
      else
        companion.nextGuard = tickCount + 3000;
    }
    else
    {
      actionMgr.handleTargetedAction( *pMember, actionId, actionTarget, 0 );
    }
    if( pMember->hasAction() )
    {
      companion.combatCast = fighting;
      companion.pCastTarget = pTarget;
      state.pNavigation->stop( i );
    }
    else
    {
      companion.nextAction = tickCount + 600;
      if( data.CastTime )
        continue;
    }
    companion.recasts[ data.RecastGroup ] = tickCount + data.RecastTime * 100;
  }

  if( refresh )
  {
    if( auto pParty = getPartyMgr().getParty( state.party ) )
      getPartyMgr().sendPartyUpdate( *pParty );
  }
}

void OfflineParty::credit( Entity::Player& owner, Entity::BNpc& npc )
{
  auto it = rosters.find( owner.getCharacterId() );
  if( it == rosters.end() || !owner.getPartyId() || it->second.party != owner.getPartyId() ||
      npc.getTerritoryId() != owner.getTerritoryId() )
    return;

  auto& state = it->second;
  if( state.pLastKill.lock().get() == &npc && state.lastDeathTime == npc.getTimeOfDeath() )
    return;
  state.pLastKill = npc.getAsBNpc();
  state.lastDeathTime = npc.getTimeOfDeath();
  auto growth = getExdData().getRow< Excel::ParamGrow >( npc.getLevel() );
  if( !growth || state.travel != TravelMode::Follow )
    return;

  const auto amount = OfflineRules::get().companionExperience( growth->data().BaseExp );
  awardExp( owner, amount, false );
}

void OfflineParty::creditFate( Entity::Player& owner, uint32_t exp )
{
  awardExp( owner, exp, false );
}

void OfflineParty::creditQuest( Entity::Player& owner, uint32_t gainedExp )
{
  // QuestMgr passes the amount already awarded at the player's rate.
  awardExp( owner, gainedExp, true );
}

void OfflineParty::awardExp( Entity::Player& owner, uint32_t amount, bool quest )
{
  auto it = rosters.find( owner.getCharacterId() );
  if( !amount || it == rosters.end() || !owner.getPartyId() || it->second.party != owner.getPartyId() )
    return;

  bool leveled = false;
  for( auto& companion : it->second.companions )
  {
    auto pMember = companion.pActor;
    if( !pMember || pMember->getPartyId() != owner.getPartyId() )
      continue;
    const bool present = companion.visible && pMember->getTerritoryId() == owner.getTerritoryId();
    if( !quest && ( !present || !pMember->isAlive() ||
                    Common::Util::distance( pMember->getPos(), owner.getPos() ) > 30.f ) )
      continue;
    auto& level = companion.earnedLevel;
    if( level >= Common::MAX_PLAYER_LEVEL )
      continue;

    uint64_t exp = static_cast< uint64_t >( pMember->getCurrentExp() ) + amount;
    const auto previous = level;
    while( level < Common::MAX_PLAYER_LEVEL )
    {
      auto row = getExdData().getRow< Excel::ParamGrow >( level );
      if( !row || !row->data().NextExp || exp < row->data().NextExp )
        break;
      exp -= row->data().NextExp;
      ++level;
    }

    if( level != previous )
    {
      leveled = true;
      const auto effective = std::min( level, owner.getEffectiveLevel() );
      if( present && effective > previous )
        Network::Util::Packet::sendActorControl( owner, pMember->getId(), Network::ActorControl::LevelUpEffect,
                                                 static_cast< uint8_t >( pMember->getClass() ), effective, previous );
      Network::Util::Packet::sendChat( owner, Common::ChatType::SystemMessage,
                                       pMember->getName() + " has attained level " + std::to_string( level ) + "!" );
    }
    if( level >= Common::MAX_PLAYER_LEVEL )
      exp = 0;
    pMember->setCurrentExp( static_cast< uint32_t >( exp ) );
    persist( companion.path, std::to_string( level ) + " " + std::to_string( exp ) );
  }

  if( leveled )
    syncLevels( owner );
}

void OfflineParty::logout( Entity::Player& owner )
{
  auto it = rosters.find( owner.getCharacterId() );
  if( it == rosters.end() )
    return;
  for( auto& companion : it->second.companions )
  {
    companion.detach();
    companion.clearEffects();
  }
  if( it->second.party && owner.getPartyId() == it->second.party && getPartyMgr().getParty( it->second.party ) )
    getPartyMgr().onDisband( owner );
  rosters.erase( it );
}

static bool testEncounterDefinitions()
{
  using namespace Sapphire::World::Encounter;
  for( const auto& path : { "dungeons/sastasha/Reef", "dungeons/sastasha/Chopper", "dungeons/sastasha/Madison", "dungeons/sastasha/Madison2",
                            "dungeons/sastasha/Denn", "trials/IfritNormal" } )
  {
    try
    {
      auto def = EncounterDefinition::load( path );
      auto pTimeline = TimelinePack::createTimelinePack( path );
      if( !pTimeline || def.version != 31 || def.participants.empty() )
        return false;
      if( def.key == "Denn" && ( def.objectBindings.at( "EntranceWall" ) != "sgpl_s1d1_bosswall" ||
                                 !def.participants.at( 1 ).timelineOnly || def.lifecycle.at( "onReset" ).size() != 4 ) )
        return false;
      if( def.key == "Ifrit" && ( pTimeline->getSubActorNames( 4126284 ).size() != 8 || !pTimeline->getSubActorNames( 4126276 ).empty() ) )
        return false;
    } catch( const std::exception& e )
    {
      Logger::error( "Failed to load encounter {}: {}", path, e.what() );
      return false;
    }
  }

  std::unordered_map< std::string, TimelineActor > actors;
  actors[ "Owner" ].setTypeBNpc( "Owner", 1 );
  actors[ "Child" ].setTypeBNpc( "Child", 2 );
  actors[ "Child" ].m_spawnTemplate = true;
  for( const auto count : { -1, 0, 5 } )
  {
    nlohmann::json step = { { "type", "bNpcSpawner" }, { "data", { { "spawnActor", "Child" }, { "count", count }, { "maxCount", 4 } } } };
    try
    {
      Timepoint().from_json( step, actors, 1 );
      return false;
    } catch( const std::invalid_argument& )
    {
      // Invalid waves must fail before spawning any actors.
    }
  }

  std::ifstream file( "data/encounterTimelines/trials/IfritNormal.json" );
  auto invalid = nlohmann::json::parse( file );
  invalid[ "actors" ][ 2 ][ "subactors" ][ 0 ][ "name" ] = "Ifrit";
  try
  {
    EncounterDefinition::parse( invalid, "duplicate" );
    return false;
  } catch( const std::invalid_argument& )
  {
    Logger::info( "Version 31 definitions, ordered subactors and duplicate rejection passed" );
  }
  return true;
}

static bool testSastashaClams( InstanceContent& instance )
{
  auto& scripts = Common::Service< Scripting::ScriptMgr >::ref();
  const auto start = Common::Util::getTimeMs();
  auto advance = [ & ]( uint64_t elapsed ) { scripts.onInstanceUpdate( instance, start + elapsed ); };
  constexpr uint32_t clamLayouts[] = { 3637470, 3637472, 3637473, 3637474, 3637475, 3637476 };
  for( const auto layout : clamLayouts )
  {
    auto pClam = instance.getActiveBNpcByLayoutId( layout );
    if( !pClam || !pClam->isAlive() || pClam->getSubActorCount() != 0 || !pClam->hasFlag( Entity::Untargetable ) )
      return false;
  }

  auto pClam = instance.getActiveBNpcByLayoutId( 3637470 );
  auto pShell = instance.getEObjByName( "Giantclam" );
  advance( 0 );
  pClam->takeDamage( 1, false );
  if( !pShell || pClam->getHp() != 319 || pShell->getAnimation() != 21 )
    return false;

  // Count actual living actors by owner, independently of the spawner's slot bookkeeping.
  auto seekers = []( const Entity::BNpcPtr& pOwner ) {
    std::set< Entity::BNpcPtr > result;
    for( const auto& pActor : pOwner->getInRangeActors() )
    {
      auto pSeeker = pActor->getAsBNpc();
      if( pSeeker && pSeeker->isAlive() && pSeeker->getBNpcNameId() == 1209 && pSeeker->getTriggerOwnerId() == pOwner->getId() )
        result.insert( pSeeker );
    }
    return result;
  };

  advance( 2000 );
  pClam->takeDamage( 1, false );
  if( seekers( pClam ).size() != 2 || pClam->hasFlag( Entity::Untargetable ) || pClam->getHp() != 318 || pShell->getAnimation() != 6 )
    return false;

  advance( 6000 );
  if( !pClam->hasFlag( Entity::Untargetable ) || pShell->getAnimation() != 21 )
    return false;

  // All six clams have opened once. The spawner places each pair independently of subactors.
  for( const auto layout : clamLayouts )
  {
    const auto wave = seekers( instance.getActiveBNpcByLayoutId( layout ) );
    if( wave.size() != 2 || Common::Util::distance( ( *wave.begin() )->getPos(), ( *wave.rbegin() )->getPos() ) < 1.f )
      return false;
  }
  advance( 12999 );
  if( seekers( pClam ).size() != 2 || !pClam->hasFlag( Entity::Untargetable ) )
    return false;
  advance( 13000 );
  const auto full = seekers( pClam );
  if( full.size() != 4 )
    return false;
  advance( 17000 );
  advance( 24000 );
  auto pNeighbor = instance.getActiveBNpcByLayoutId( 3637472 );
  if( seekers( pClam ) != full || seekers( pNeighbor ).size() != 4 )
    return false;

  // Three vacancies require two openings. The last vacancy must only produce one add.
  auto pSurvivor = *full.begin();
  for( const auto& pSeeker : full )
    if( pSeeker != pSurvivor )
      pSeeker->takeDamage( pSeeker->getHp(), false );
  advance( 28000 );
  if( seekers( pClam ).size() != 1 )
    return false;
  advance( 35000 );
  if( seekers( pClam ).size() != 3 || seekers( pNeighbor ).size() != 4 )
    return false;
  advance( 39000 );
  advance( 46000 );
  const auto refilled = seekers( pClam );
  if( refilled.size() != 4 || !refilled.count( pSurvivor ) )
    return false;

  pSurvivor->takeDamage( pSurvivor->getHp(), false );
  pClam->takeDamage( pClam->getHp(), false );
  advance( 50000 );
  advance( 57000 );
  if( pShell->getAnimation() != 14 || seekers( pClam ).size() != 3 )
    return false;

  for( const auto& name : { "Captainsquarterskey", "WaveriderGatekey", "KeytotheHole", "Exit" } )
    if( !instance.getEObjByName( name )->getPermissionInvisibility() )
      return false;

  Logger::info( "Sastasha clam vulnerability, two seekers per opening, four per clam, partial refills, death and hidden keys passed" );
  return true;
}

static bool testSastashaProgression( InstanceContent& instance )
{
  using namespace Sapphire::World::Encounter;
  auto& scripts = Common::Service< Scripting::ScriptMgr >::ref();
  auto& events = Common::Service< Manager::EventMgr >::ref();
  auto pPlayer = Entity::make_Player();
  pPlayer->setId( 0x10000001 );
  pPlayer->setTerritoryId( instance.getGuId() );
  pPlayer->setTerritoryTypeId( instance.getTerritoryTypeId() );
  pPlayer->setHp( 100 );
  const auto director = instance.getDirectorId();
  const auto start = Common::Util::getTimeMs();
  auto advance = [ & ]( uint64_t elapsed ) { scripts.onInstanceUpdate( instance, start + elapsed ); };
  auto touch = [ & ]( const char* name, bool scene = false ) {
    auto pObject = instance.getEObjByName( name );
    pPlayer->setPos( pObject->getPos(), false );
    events.eventStart( *pPlayer, pObject->getId(), director, Event::EventHandler::Talk, 0, 0 );
    instance.onTalk( *pPlayer, director, pObject->getId() );
    if( scene )
      events.handleReturnEventScene( *pPlayer, director, 1, 0, 1, { 0 } );
    if( auto pAction = pPlayer->getCurrentAction() )
    {
      pAction->execute();
      pPlayer->setCurrentAction( nullptr );
    }
    events.checkEvent( *pPlayer, director );
  };

  auto pSwitch = instance.getEObjByName( "Inconspicuousswitch" );
  const char* correct = nullptr;
  for( const auto name : { "Bluecoralformation", "Redcoralformation", "Greencoralformation" } )
  {
    if( instance.getEObjByName( name )->getBaseId() == instance.getCustomVar( 0 ) )
      correct = name;
    else
      touch( name, true );
  }
  if( !correct || !pSwitch->getPermissionInvisibility() || !instance.getActiveBNpcByLayoutId( 4217967 ) ||
      !instance.getActiveBNpcByLayoutId( 4217968 ) )
    return false;
  touch( correct, true );
  touch( "Inconspicuousswitch" );
  auto pChopper = instance.getActiveBNpcByLayoutId( 4035011 );
  if( !pChopper || !instance.getEObjByName( "Hiddendoor" )->isCollisionEnabled() )
    return false;
  pChopper->setHp( 0 );
  advance( 100 );
  touch( "Inconspicuousswitch" );
  if( instance.getEObjByName( "Hiddendoor" )->isCollisionEnabled() )
    return false;
  Logger::info( "Sastasha coral traps, switch and Chopper passed" );

  auto pFirst = instance.getActiveBNpcByLayoutId( 3988325 );
  if( !pFirst )
    return false;
  pFirst->takeDamage( pFirst->getHp(), false );
  advance( 200 );
  auto pGuard = instance.getActiveBNpcByLayoutId( 3981878 );
  if( !pFirst->isAlive() || !pFirst->hasFlag( Entity::Untargetable ) || !pGuard ||
      instance.getEObjByName( "Rambadedoor" )->isCollisionEnabled() )
    return false;

  touch( "KeytotheHole" );
  touch( "TheHole", true );
  if( instance.getEObjByName( "TheHole" )->isCollisionEnabled() || !instance.getActiveBNpcByLayoutId( 4138739 ) ||
      !instance.getActiveBNpcByLayoutId( 4142096 ) )
    return false;

  touch( "Captainsquarters" );
  if( !instance.getEObjByName( "Captainsquarters" )->isCollisionEnabled() )
    return false;
  pGuard->takeDamage( pGuard->getHp(), false );
  touch( "Captainsquarterskey" );
  touch( "Captainsquarters", true );
  auto pReaver = instance.getActiveBNpcByLayoutId( 3282344 );
  if( !pReaver || instance.getEObjByName( "Captainsquarters" )->isCollisionEnabled() )
    return false;
  pReaver->takeDamage( pReaver->getHp(), false );
  touch( "WaveriderGatekey" );
  touch( "WaveriderGate", true );
  if( instance.getEObjByName( "WaveriderGate" )->isCollisionEnabled() )
    return false;
  Logger::info( "Madison retreat, key drops and Waverider Gate passed" );

  auto pSecond = instance.getEncounter( "Madison2" );
  auto pGate = instance.getEObjByName( "sgbg_s1d1_m1_pri1" );
  auto pCaptain = pSecond->getBNpc( 4035056 );
  if( !pCaptain || !pSecond->getBNpc( 3978797 ) || !pSecond->getBNpc( 3988324 ) ||
      !pGate->isCollisionEnabled() || pSecond->getBNpc( 3988322 ) )
    return false;
  pPlayer->setPos( pCaptain->getPos(), false );
  pSecond->getBNpc( 3978797 )->aggro( pPlayer );
  advance( 300 );
  pCaptain->setHp( pCaptain->getMaxHp() / 2 );
  advance( 400 );
  advance( 500 );
  for( auto layout : { 3988322, 3988323, 4087814, 4087815 } )
  {
    auto pDog = pSecond->getBNpc( layout );
    if( !pDog || !pDog->hateListHasActor( pPlayer ) || pGate->isCollisionEnabled() )
    {
      Logger::error( "Madison hound {} missing or idle, gate closed {}", layout, pGate->isCollisionEnabled() );
      return false;
    }
  }
  pSecond->reset();
  if( !pGate->isCollisionEnabled() || pSecond->getBNpc( 3988322 ) )
    return false;
  pCaptain = pSecond->getBNpc( 4035056 );
  pCaptain->takeDamage( pCaptain->getHp(), false );
  advance( 600 );
  if( !pCaptain->isAlive() || !pCaptain->hasFlag( Entity::Untargetable ) || pSecond->getStatus() != EncounterStatus::SUCCESS )
    return false;
  advance( 9000 );
  if( instance.getActiveBNpcByLayoutId( 3988325 ) || instance.getActiveBNpcByLayoutId( 4035056 ) )
    return false;
  Logger::info( "Madison crew, four hounds, enmity, reset and retreat passed" );

  auto pDenn = instance.getEncounter( "Denn" );
  auto pBoss = pDenn->getBNpc( 3978771 );
  auto pTimeline = pDenn->getTimelinePack();
  if( !pBoss || !pTimeline || !instance.getActiveBNpcByLayoutId( 4334189 ) || !instance.getActiveBNpcByLayoutId( 4334190 ) )
    return false;
  // Idle must only replace the two active animation bits, preserving independent flags.
  auto pGrate = instance.getEObjByName( "Unnaturalripples" );
  pGrate->setAnimation( 0x10 );
  pTimeline->requestPhaseTransition( "Unnaturalripples", "Setup Phase" );
  if( pGrate->getAnimation() != 0x10 )
    return false;
  pGrate->setAnimation( 0x15 );
  pTimeline->requestPhaseTransition( "Unnaturalripples", "Setup Phase" );
  if( pGrate->getAnimation() != 0x1A )
    return false;
  pTimeline->requestPhaseTransition( "Unnaturalripples", "Setup Phase" );
  if( pGrate->getAnimation() != 0x1A )
    return false;
  pPlayer->setPos( pBoss->getPos(), false );
  pBoss->aggro( pPlayer );
  pBoss->setHp( pBoss->getMaxHp() * 8 / 10 );
  advance( 9100 );
  advance( 9200 );
  if( instance.getActiveBNpcByLayoutId( 4334189 ) || instance.getActiveBNpcByLayoutId( 4334190 ) )
    return false;
  if( !pTimeline->isPhaseActive( "Unnaturalripples_2", "Bubbles" ) ||
      !pTimeline->isPhaseActive( "Unnaturalripples", "Bubbles" ) ||
      pTimeline->isPhaseActive( "Unnaturalripples_1", "Bubbles" ) )
    return false;
  touch( "Unnaturalripples_2" );
  if( !pTimeline->isPhaseActive( "Unnaturalripples_2", "Bubbles Interrupt" ) )
    return false;
  pBoss->setHp( pBoss->getMaxHp() * 6 / 10 );
  advance( 19100 );
  pBoss->setHp( pBoss->getMaxHp() * 4 / 10 );
  advance( 28100 );
  advance( 43000 );
  if( !pTimeline->isPhaseActive( "Unnaturalripples_3", "Bubbles" ) || pDenn->getBNpc( 3978761 ) )
    return false;
  advance( 43600 );
  if( pDenn->getBNpc( 4064937 ) || !pDenn->getBNpc( 4064938 ) || !pDenn->getBNpc( 3978761 ) || !pDenn->getBNpc( 3978770 ) )
  {
    Logger::error( "Denn guard spawn or interruption failed" );
    return false;
  }
  Logger::info( "Denn guard and interrupt passed" );
  pDenn->reset();
  if( pDenn->getBNpc( 4064938 ) || instance.getEObjByName( "Unnaturalripples_3" )->getAnimation() != 10 )
    return false;
  // A slow pull releases the first two grates even if the later HP thresholds never fire.
  pBoss = pDenn->getBNpc( 3978771 );
  pBoss->aggro( pPlayer );
  pBoss->setHp( pBoss->getMaxHp() * 8 / 10 );
  advance( 45000 );
  advance( 45100 );
  advance( 90099 );
  if( pDenn->getBNpc( 3978761 ) || pDenn->getBNpc( 4064937 ) )
    return false;
  advance( 90100 );
  for( auto layout : { 3978761, 4064937 } )
  {
    auto pGuard = pDenn->getBNpc( layout );
    if( !pGuard || !pGuard->hateListHasActor( pPlayer ) )
      return false;
  }
  if( pDenn->getBNpc( 3978770 ) || pDenn->getBNpc( 4064938 ) )
    return false;
  Logger::info( "Denn 45-second release and guard enmity passed" );
  pDenn->reset();
  pDenn->getBNpc( 3978771 )->setHp( 0 );
  Logger::info( "Denn reset passed" );
  advance( 90200 );
  if( instance.getState() != InstanceContentState::DutyFinished || instance.getEObjByName( "Exit" )->getPermissionInvisibility() )
    return false;
  Logger::info( "Denn bubbles, interruption, guard spawn, reset and duty completion passed" );
  return true;
}

static bool testEncounterInstances()
{
  using namespace Sapphire::World::Encounter;
  auto& mgr = Common::Service< Manager::TerritoryMgr >::ref();
  for( const auto contentId : { 4u, 20001u } )
  {
    InstanceContentPtr pInstance;
    for( const auto& [ id, pCondition ] : getExdData().getRows< Excel::ContentFinderCondition >() )
    {
      if( pCondition->data().InstanceContentId != contentId )
        continue;
      if( auto pZone = mgr.createInstanceContent( id ) )
        pInstance = pZone->getAsInstanceContent();
      break;
    }
    if( !pInstance )
      return false;

    if( contentId == 4 )
    {
      try
      {
        if( !testSastashaClams( *pInstance ) || !testSastashaProgression( *pInstance ) )
          return false;
      } catch( const std::exception& e )
      {
        Logger::error( "Sastasha progression failed: {}", e.what() );
        return false;
      }
    }
    else
    {
      auto pEncounter = pInstance->getControllerEncounter();
      if( !pEncounter )
        return false;
      auto pHelper = pEncounter->getBNpc( 4126284 );
      auto pBoss = pEncounter->getBNpc( 4126276 );
      if( !pHelper || !pBoss || pHelper->getSubActorCount() != 8 || pBoss->getSubActorCount() ||
          !pHelper->hasFlag( Entity::Invisible ) || pEncounter->getBNpc( 4126281 ) || pBoss->getMaxHp() != 13884 )
        return false;
      auto pNail = pEncounter->spawnParticipant( 4126281 );
      if( !pNail || pNail != pEncounter->spawnParticipant( 4126281 ) )
        return false;
      // Run the real outer plume schedule. Each cast must keep its own ground position.
      auto pTimeline = pEncounter->getTimelinePack();
      const auto original = pHelper->getPos();
      const auto now = Common::Util::getTimeMs();
      pTimeline->requestPhaseTransition( "Ifrit (LID 4126284)", "Plumes Out" );
      pTimeline->update( now );
      pTimeline->update( now + 150 );
      std::set< uint32_t > results;
      for( const auto& name : pTimeline->getSubActorNames( 4126284 ) )
      {
        auto pChild = pHelper->getSubActor( name );
        if( !pChild || !pChild->pAction || pChild->pAction->getId() != 734 ||
            pChild->pAction->getPos().x != pChild->pos.x || pChild->pAction->getPos().z != pChild->pos.z )
        {
          Logger::error( "Missing or misplaced plume {}", name );
          return false;
        }
        results.insert( pChild->pAction->getResultId() );
      }
      if( results.size() != 8 || pHelper->getCurrentAction() || pHelper->getPos().x != original.x || pHelper->getPos().z != original.z ||
          !pBoss->hasFlag( Entity::Immobile ) || pBoss->getAgentId() != -1 )
        return false;
      pBoss->removeFlag( Entity::Immobile );
      if( pInstance->getNaviProvider() && pBoss->getAgentId() == -1 )
        return false;
      pBoss->setFlag( Entity::Immobile );
      if( pBoss->getAgentId() != -1 )
        return false;
      pEncounter->reset();
      if( pHelper->getSubActor( "Ifrit (LID 4126284) <subactor 1>" )->pAction )
        return false;
      Logger::info( "Eight simultaneous outer plumes and cast cleanup passed" );
      auto pReplacement = pEncounter->getBNpc( 4126284 );
      if( pInstance->getActiveBNpcByEntityId( pHelper->getId() ) || pEncounter->getBNpc( 4126281 ) ||
          !pReplacement || pReplacement->getSubActorCount() != 8 )
        return false;
      pEncounter->getBNpc( 4126276 )->setHp( 0 );
      pEncounter->update( Common::Util::getTimeMs() );
      if( pEncounter->getStatus() != EncounterStatus::SUCCESS || pEncounter->getBNpc( 4126284 ) )
        return false;
      Logger::info( "Required boss completion and supporting actor removal passed" );
    }
    mgr.removeTerritoryInstance( pInstance->getGuId() );
  }
  Logger::info( "Sastasha and Ifrit instance bindings, mechanics, deferred actors and resets passed" );
  return true;
}

static bool testSubActors( Entity::BNpc& parent, Entity::Player& viewer )
{
  auto pFirst = parent.getSubActor( "First" );
  auto pSecond = parent.getSubActor( "Second" );
  if( !pFirst || !pSecond || pFirst->ordinal != 1 || pSecond->ordinal != 2 )
    return false;

  NpcSpawnPacket main( parent, viewer );
  NpcSpawnPacket first( parent, viewer, pFirst );
  NpcSpawnPacket second( parent, viewer, pSecond );
  if( main.getSourceActor() != parent.getId() || first.getSourceActor() != Common::INVALID_GAME_OBJECT_ID ||
      second.getSourceActor() != Common::INVALID_GAME_OBJECT_ID || first.data().ParentId != parent.getId() ||
      second.data().LayoutId != main.data().LayoutId || first.data().Index == second.data().Index ||
      main.data().Index == first.data().Index || main.data().Index == second.data().Index ||
      !first.data().PermissionInvisibility || !( first.data().Flag & 8 ) )
    return false;

  auto& mgr = Common::Service< Manager::ActionMgr >::ref();
  auto pos = parent.getPos();
  pos.x += 3.f;
  if( !mgr.handleSubActorAction( parent, *pFirst, 733, parent.getId(), pos ) ||
      !mgr.handleSubActorAction( parent, *pSecond, 733, parent.getId(), parent.getPos() ) ||
      !pFirst->pAction || !pSecond->pAction || parent.getCurrentAction() ||
      pFirst->pAction->getResultId() == pSecond->pAction->getResultId() ||
      pFirst->pAction->getPos().x != pos.x || pSecond->pAction->getPos().x != parent.getPos().x )
    return false;
  pFirst->interrupt();
  if( pFirst->pAction || !pSecond->pAction )
    return false;
  parent.cancelSubActors();
  Logger::info( "Subactor packet slots, concurrent casts and independent cancellation passed" );
  return !pSecond->pAction;
}

static bool testQuestBattle( uint32_t questId, uint16_t battleId, bool wipe )
{
  auto& mgr = Common::Service< Manager::TerritoryMgr >::ref();
  auto& events = Common::Service< Manager::EventMgr >::ref();
  auto& scripts = Common::Service< Scripting::ScriptMgr >::ref();
  auto failed = [ & ]( int line )
  {
    Logger::error( "Quest battle {} smoke check failed at line {}", battleId, line );
    return false;
  };
  auto pZone = mgr.createQuestBattle( questId, battleId );
  auto pBattle = pZone ? pZone->getAsQuestBattle() : nullptr;
  if( !pBattle || pBattle->getQuestId() != questId )
    return failed( __LINE__ );

  struct TestPlayer : Entity::Player
  {
    TestPlayer()
    {
      m_maxHp = 100;
      m_maxMp = 100;
    }
  };
  auto pPlayer = std::make_shared< TestPlayer >();
  pPlayer->setId( 0x10000001 );
  pPlayer->setTerritoryId( pBattle->getGuId() );
  pPlayer->setTerritoryTypeId( pBattle->getTerritoryTypeId() );
  pPlayer->setHp( 100 );
  pPlayer->setLoadingComplete( true );
  const bool leia = battleId == 14;
  const uint8_t entry = leia ? 3 : 2;
  auto& quest = pPlayer->getQuestByIndex( 0 );
  quest = World::Quest( static_cast< uint16_t >( questId ), entry, 0 );

  const auto director = pBattle->getDirectorId();
  pBattle->onBeforePlayerZoneIn( *pPlayer );
  pBattle->onPlayerZoneIn( *pPlayer );
  pBattle->onInitDirector( *pPlayer );
  events.eventStart( *pPlayer, pPlayer->getId(), director, Event::EventHandler::EnterTerritory, 1, 0 );
  pBattle->onEnterTerritory( *pPlayer, director, 0, 0 );
  auto scene = [ & ]( uint16_t id )
  {
    events.handleReturnEventScene( *pPlayer, director, id, 0, 0, {} );
  };
  scene( 1 );
  auto now = Common::Util::getTimeMs();
  pBattle->onUpdate( now );
  now += pBattle->instanceStartDelay;
  pBattle->onUpdate( now );
  scene( 60000 );
  auto pEncounter = pBattle->getEncounter( leia ? "LeiasLegacy" : "ToGuardaGuardian" );
  if( !pEncounter || pBattle->getState() != Event::Director::DutyInProgress )
    return failed( __LINE__ );
  auto advance = [ & ]( uint64_t delta = 100 )
  {
    now += delta;
    pEncounter->update( now );
  };
  auto actor = [ & ]( uint32_t layout ) { return pEncounter->getBNpc( layout ); };
  auto defeat = [ & ]( std::initializer_list< uint32_t > layouts )
  {
    for( auto layout : layouts )
    {
      auto pNpc = actor( layout );
      if( !pNpc )
        return false;
      pNpc->setHp( 0 );
    }
    return true;
  };
  advance();
  if( leia )
  {
    auto pAlly = actor( 4097283 );
    if( !pAlly || pAlly->getBNpcNameId() != 752 || !actor( 2319770 ) ||
        actor( 2319770 )->hateListGetHighest() != pPlayer ||
        !actor( 2319771 ) || actor( 2319771 )->hateListGetHighest() != pAlly )
      return failed( __LINE__ );
    if( wipe )
    {
      pAlly->setHp( 0 );
      advance();
    }
    else
    {
      pAlly->setHp( 320 );
      advance( 1200 );
      if( !pAlly->getCurrentAction() || pAlly->getCurrentAction()->getId() != 120 )
        return failed( __LINE__ );
      if( !defeat( { 2319770, 2319771, 2319772 } ) )
        return failed( __LINE__ );
      advance();
      if( pBattle->getState() != Event::Director::DutyInProgress )
        return failed( __LINE__ );
      if( !defeat( { 2319773 } ) )
        return failed( __LINE__ );
      advance();
      if( pAlly->getCurrentAction() )
        return failed( __LINE__ );
    }
  }
  else
  {
    if( !actor( 4089289 ) || !actor( 4089300 ) || actor( 4089289 )->hateListGetHighest() != actor( 4089300 ) ||
        actor( 3803263 ) || actor( 3854784 ) )
      return failed( __LINE__ );
    if( !wipe )
    {
      if( !defeat( { 4089296, 4089297, 4089298, 4089292, 4089293, 4089294 } ) )
        return failed( __LINE__ );
      advance();
      if( !actor( 3803263 ) || actor( 4089330 ) )
        return failed( __LINE__ );
      if( !defeat( { 3803263, 3803264, 4089325, 3803269, 3803267, 3803268 } ) )
        return failed( __LINE__ );
      advance();
      advance();
      if( actor( 4089330 ) )
        return failed( __LINE__ );
      advance( 3000 );
      if( !actor( 4089330 ) )
        return failed( __LINE__ );
    }
    actor( 4089289 )->setHp( 0 );
    advance();
    advance();
    if( !pPlayer->getEvent( director ) || !pBattle->getBNpcs().empty() || pBattle->getSequence() == 7 )
      return failed( __LINE__ );
    scene( 6 );
    advance();
    if( pBattle->getSequence() != 7 || !actor( 4089338 ) || !actor( 3854784 ) || actor( 4018837 ) )
      return failed( __LINE__ );
    if( wipe )
    {
      pPlayer->setHp( 0 );
      pBattle->onUpdate( now );
    }
    else
    {
      actor( 4089338 )->setHp( 0 );
      advance();
      if( !actor( 4018837 ) || !actor( 4018839 ) || actor( 4018837 )->hateListGetHighest() != actor( 3854784 ) )
        return failed( __LINE__ );
      actor( 3854784 )->setHp( 0 );
      advance();
    }
  }

  if( quest.getSeq() != entry || !pBattle->getBNpcs().empty() )
    return failed( __LINE__ );
  if( wipe )
  {
    pBattle->onUpdate( now + 100 );
    if( pBattle->getState() != Event::Director::DutyFailed || pBattle->getSequence() != 0xfe )
      return failed( __LINE__ );
  }
  else
  {
    if( pBattle->getState() != Event::Director::DutyFinished || !pPlayer->getEvent( director ) )
      return failed( __LINE__ );
    scene( 60001 );
    // Exercise the completion callback without queuing a world transfer for the test player.
    if( !pPlayer->getEvent( director ) || !scripts.onDutyComplete( *pBattle, *pPlayer ) || quest.getSeq() != entry + 1 )
      return failed( __LINE__ );
    events.eventFinish( *pPlayer, director, 1 );
  }
  pBattle->onLeaveTerritory( *pPlayer );
  if( !wipe )
  {
    auto pShroud = mgr.getTerritoryByTypeId( 148 );
    if( !pShroud )
      return failed( __LINE__ );
    pPlayer->setTerritoryId( pShroud->getGuId() );
    pPlayer->setTerritoryTypeId( pShroud->getTerritoryTypeId() );
    if( leia )
    {
      events.eventStart( *pPlayer, 3857282, questId, Event::EventHandler::Talk, 0, 0 );
      scripts.onTalk( *pPlayer, 3857282, questId );
      events.handleReturnEventScene( *pPlayer, questId, 11, 0, 0, {} );
      if( quest.getSeq() != 5 || quest.getUI8BH() != 1 )
        return failed( __LINE__ );
    }
    else
    {
      events.eventStart( *pPlayer, pPlayer->getId(), questId, Event::EventHandler::EnterTerritory, 0, 148 );
      scripts.onEnterTerritory( *pPlayer, questId, 0, 0 );
      events.handleReturnEventScene( *pPlayer, questId, 20, 0, 0, {} );
      if( quest.getSeq() != 255 )
        return failed( __LINE__ );
    }
  }
  Logger::info( "Quest battle {} timeline {} passed", battleId, wipe ? "failure" : "retry and completion" );
  return pBattle->getEncounters().empty() && !pBattle->getPlayerPtr();
}

static bool testGridaniaQuests( Sapphire::Territory& zone )
{
  auto& scripts = Common::Service< Scripting::ScriptMgr >::ref();
  auto& events = Common::Service< Manager::EventMgr >::ref();
  auto pPlayer = Entity::make_Player();
  pPlayer->setId( 0x10000001 );
  pPlayer->setTerritoryId( zone.getGuId() );
  pPlayer->setTerritoryTypeId( zone.getTerritoryTypeId() );
  pPlayer->setHp( 100 );

  // Seed the slot in memory and decline the reward to avoid inserting or deleting a saved quest.
  auto& quest = pPlayer->getQuestByIndex( 0 );
  auto interact = [ & ]( uint32_t actor, uint16_t scene, uint32_t result = 0 )
  {
    const uint32_t eventId = 0x10000 | quest.getId();
    events.eventStart( *pPlayer, actor, eventId, Event::EventHandler::Talk, 0, 0 );
    if( !scripts.onTalk( *pPlayer, actor, eventId ) )
      return false;
    if( auto pAction = pPlayer->getCurrentAction() )
    {
      pAction->execute();
      pPlayer->setCurrentAction( nullptr );
    }
    const auto pEvent = pPlayer->getEvent( eventId );
    const bool played = pEvent && pEvent->hasPlayedScene();
    if( played )
      events.handleReturnEventScene( *pPlayer, eventId, scene, 0, 1, { result } );
    else
      events.checkEvent( *pPlayer, eventId );
    return played;
  };
  auto kill = [ & ]( uint32_t base, uint32_t name, uint8_t count )
  {
    auto pInfo = std::make_shared< Common::BNpcCacheEntry >();
    pInfo->BaseId = base;
    pInfo->NameId = name;
    pInfo->Level = 10;
    auto pEnemy = std::make_shared< Entity::BNpc >( 0x4ffffffe, pInfo, zone, 100, Common::Enemy );
    for( uint8_t i = 0; i < count; ++i )
      scripts.onBNpcKill( { *pPlayer, *pEnemy } );
  };

  struct Delivery
  {
    uint16_t questId;
    uint32_t giver;
    uint32_t recipient;
    uint32_t enemy;
    uint8_t required;
  };
  const Delivery deliveries[] =
  {
    { 98, 1146918, 1146918, 32, 4 },
    { 128, 1145504, 1145816, 43, 8 },
    { 156, 1145876, 1145876, 22, 6 },
    { 157, 1145877, 1145877, 10, 6 },
  };
  for( const auto& delivery : deliveries )
  {
    quest = World::Quest( delivery.questId, 0, 0 );
    if( !interact( delivery.giver, 0, 1 ) || quest.getSeq() != 1 )
      return false;
    kill( delivery.enemy, delivery.enemy, delivery.required - 1 );
    if( quest.getSeq() != 1 || quest.getUI8AL() != delivery.required - 1 || quest.getUI8BH() != quest.getUI8AL() )
      return false;
    kill( delivery.enemy, delivery.enemy, 2 );
    if( quest.getSeq() != 255 || quest.getUI8BH() != delivery.required || quest.getUI8AL() ||
        !interact( delivery.recipient, 1, 1 ) || !pPlayer->getEvent( 0x10000 | delivery.questId ) )
      return false;
    events.handleReturnEventScene( *pPlayer, 0x10000 | delivery.questId, 100, 0, 1, { 0 } );
    if( quest.getSeq() != 255 || pPlayer->getEventCount() )
      return false;
  }
  // The old Eggs over Queasy script reached the reward with only the kill counter set.
  quest = World::Quest( 128, 255, 0 );
  quest.setUI8AL( 7 );
  if( !interact( 1145816, 1 ) || quest.getUI8BH() != 8 || quest.getUI8AL() || !pPlayer->getEvent( 65664 ) )
    return false;
  events.handleReturnEventScene( *pPlayer, 65664, 99, 0, 0, {} );
  Logger::info( "Gridania hunt deliveries, saved egg count and reward cancellation passed" );

  quest = World::Quest( 376, 1, 0 );
  const auto briefing = quest;
  kill( 771, 218, 4 );
  if( quest != briefing )
    return false;
  quest.setSeq( 2 );
  if( quest == briefing )
    return false;
  kill( 771, 218, 4 );
  if( quest.getSeq() != 255 )
    return false;

  quest = World::Quest( 195, 1, 0 );
  if( !interact( 2552655, 1 ) || quest.getSeq() != 255 || quest.getUI8BH() != 1 ||
      !interact( 1146933, 2 ) || !pPlayer->getEvent( 65731 ) )
    return false;
  events.handleReturnEventScene( *pPlayer, 65731, 97, 0, 0, {} );

  quest = World::Quest( 125, 1, 0 );
  kill( 142, 605, 1 );
  if( quest.getUI8AL() || !interact( 1450121, 1 ) || interact( 1450121, 1 ) || quest.getUI8BH() != 1 )
    return false;
  kill( 142, 120, 7 );
  if( quest.getUI8AL() != 6 || !interact( 1450123, 3 ) || !interact( 1450125, 5 ) ||
      !interact( 2649988, 6 ) || quest.getSeq() != 2 || quest.getUI8BH() != 4 ||
      interact( 1145490, 8 ) || !interact( 1161162, 7 ) || quest.getSeq() != 255 ||
      !interact( 1145490, 8, 1 ) || !pPlayer->getEvent( 65661 ) )
    return false;
  events.handleReturnEventScene( *pPlayer, 65661, 88, 0, 1, { 0 } );
  Logger::info( "Gridania briefing, glimshroom, unique eggs and two-stage delivery passed" );
  return !pPlayer->getEventCount() && quest.getSeq() == 255;
}

static bool testCompanionMovement()
{
  struct TestMember : Entity::Player
  {
    bool warped = false;

    void setPos( float x, float y, float z, bool broadcastUpdate, bool sendPacketToSelf ) override
    {
      warped = true;
    }
  };

  auto pMember = std::make_shared< TestMember >();
  pMember->setId( FIRST_COMPANION_ID );
  pMember->Chara::setPos( { 0.f, 0.f, 0.f }, false );
  pMember->setRot( 0.f );
  auto pWalk = moveCompanion( *pMember, { 0.f, 0.f, 0.24f }, 2.4f );
  auto pRun = moveCompanion( *pMember, { 0.f, 0.f, 0.91f }, 6.7f );
  if( pMember->warped || pMember->getPos().z != 0.91f || pWalk->data().flag != Common::MoveType::Walking ||
      pWalk->data().speed != 24 || pRun->data().flag != Common::MoveType::Running || pRun->data().speed != 67 ||
      pRun->getSourceActor() != pMember->getId() || pRun->getTargetActor() != pMember->getId() ||
      pRun->data().pos[ 2 ] != Common::Util::floatToUInt16( 0.91f ) )
    return false;

  pMember->setRot( 3.1f );
  moveCompanion( *pMember, { -0.05f, 0.f, 0.f }, 9.f );
  if( pMember->warped || pMember->getRot() < -PI || pMember->getRot() > -3.f )
    return false;

  Logger::info( "Companion walking and running without position warps passed" );
  return true;
}

bool OfflineParty::smokeTest()
{
  if( !testCompanionMovement() || !testEncounterDefinitions() || !testEncounterInstances() ||
      !testQuestBattle( 65697, 14, true ) || !testQuestBattle( 65697, 14, false ) ||
      !testQuestBattle( 65983, 12, true ) || !testQuestBattle( 65983, 12, false ) )
    return false;
  // The launcher supplies distinct rates to catch swapped or missing settings.
  auto rules = OfflineRules::get();
  if( OfflineRules::scale( 100, rules.questExp ) != 175 || OfflineRules::scale( 12, rules.explorationExp ) != 15 ||
      OfflineRules::scale( 100, rules.huntingLogExp ) != 300 || rules.companionExperience( 100 ) != 75 ||
      rules.craftingExp != 200 || rules.gatheringExp != 50 ||
      OfflineRules::scale( 80, rules.questGil ) != 180 || rules.monsterGil != 23 || rules.lootRolls != 2 )
    return false;
  rules.partyExp.reset();
  if( rules.companionExperience( 100 ) != 250 || OfflineRules::scale( 100, 0 ) ||
      OfflineRules::scale( UINT32_MAX, 2000 ) != UINT32_MAX )
    return false;
  Logger::info( "Offline reward rates, companion matching and limits passed" );

  // Exercise the real world managers without creating a character in the save.
  struct TestEnemy : Entity::BNpc {
    explicit TestEnemy( uint8_t level = 1 ) : m_testLevel( level )
    {
      m_radius = 0.5f;
      setClass( Common::ClassJob::Gladiator );
      m_status = Common::ActorStatus::Idle;
      m_invincibilityType = Common::InvincibilityNone;
      m_maxHp = 1000;
      m_hp = m_maxHp;
    }

    uint8_t getLevel() const override { return m_testLevel; }
    void spawn( Entity::PlayerPtr ) override {}
    uint8_t m_testLevel;
  };

  const auto original = partyFolder;
  partyFolder = "../../../build/party-test-" + std::to_string( Common::Util::getTimeMs() ) + "/";
  fs::create_directories( partyFolder );

  auto pOwner = Entity::make_Player();
  auto& playerMgr = Common::Service< Manager::PlayerMgr >::ref();
  pOwner->setId( FIRST_COMPANION_ID - 1 );
  if( playerMgr.findPlayer( pOwner->getId() ) )
    return false;
  pOwner->m_characterId = 123;
  pOwner->setClassJob( Common::ClassJob::Gladiator );
  pOwner->setLevel( 20 );
  pOwner->m_maxHp = 100;
  pOwner->m_hp = 100;
  pOwner->m_maxMp = 100;
  pOwner->m_mp = 100;
  pOwner->m_tp = 1000;
  pOwner->setConnected( true );
  pOwner->setLoadingComplete( true );

  auto& territoryMgr = Common::Service< Manager::TerritoryMgr >::ref();
  auto pCity = territoryMgr.getTerritoryByTypeId( 132 );
  auto pZone = territoryMgr.getTerritoryByTypeId( 148 );
  if( !pZone || !Manager::FateSmokeTest::run( *pZone ) || !testGridaniaQuests( *pZone ) )
    return false;
  Common::Vector3 start{};
  if( !pCity || !CompanionNavigation::smokeTest( pCity->getNaviProvider(), start ) )
    return false;
  if( !pZone || !CompanionNavigation::smokeTest( pZone->getNaviProvider(), start ) )
    return false;
  pOwner->setTerritoryId( pZone->getGuId() );
  pOwner->setTerritoryTypeId( pZone->getTerritoryTypeId() );
  pOwner->setPos( start, false );
  std::strcpy( pOwner->m_name, "Local Test" );
  playerMgr.m_playerMapById[ pOwner->getId() ] = pOwner;
  if( !testPlayerConditions( *pOwner ) )
    return false;
  persist( partyFolder + "123.party", "1 19 1" );
  update( *pOwner, 1000 );
  auto& companions = rosters.at( 123 ).companions;
  auto pFirst = companions[ 0 ].pActor;
  auto pThird = companions[ 2 ].pActor;
  if( !pFirst || !pThird || companions[ 1 ].pActor || !companions[ 0 ].visible || !pOwner->getPartyId() ||
      pFirst->getLevel() != 1 || pFirst->getCurrentExp() != 0 || pFirst->getPartyId() != pOwner->getPartyId() )
    return false;

  auto pMob = std::make_shared< TestEnemy >();
  pMob->setTerritoryId( pOwner->getTerritoryId() );
  pMob->setPos( start, false );
  credit( *pOwner, *pMob );
  auto exp = pFirst->getCurrentExp();
  credit( *pOwner, *pMob );
  if( !exp || exp != pFirst->getCurrentExp() || pThird->getCurrentExp() != exp || !pFirst->getMaxHp() ||
      pFirst->getStatValue( Common::BaseParam::Strength ) == 0 )
    return false;
  if( handleCommand( *pOwner, "!help" ) || handleCommand( *pOwner, "!call" ) ||
      !handleCommand( *pOwner, "!vparty" ) || !handleCommand( *pOwner, "!vparty list" ) )
    return false;
  handleCommand( *pOwner, "!vparty call 2" );
  if( find( FIRST_COMPANION_ID + 1 ) )
    return false;
  if( pFirst->getStatValue( Common::BaseParam::Vitality ) == pThird->getStatValue( Common::BaseParam::Vitality ) &&
      pFirst->getStatValue( Common::BaseParam::Strength ) == pThird->getStatValue( Common::BaseParam::Strength ) &&
      pFirst->getStatValue( Common::BaseParam::Intelligence ) ==
              pThird->getStatValue( Common::BaseParam::Intelligence ) )
    return false;
  companions[ 0 ].shield = 7;
  companions[ 0 ].shieldUntil = Common::Util::getTimeMs() + 5000;
  pOwner->takeDamage( 15, false );
  if( pOwner->getHp() != 92 || absorb( *pOwner, 15 ) != 15 )
    return false;
  companions[ 0 ].nextAction = 4500;
  handleCommand( *pOwner, "!vparty dismiss 01" );
  if( find( FIRST_COMPANION_ID ) || companions[ 0 ].visible || find( FIRST_COMPANION_ID + 2 ) != pThird ||
      getPartyMgr().getParty( pOwner->getPartyId() )->PartyCount != 2 )
    return false;
  handleCommand( *pOwner, "!vparty call   eDRIC Valmont  " );
  update( *pOwner, 1300 );
  credit( *pOwner, *pMob );
  if( !find( FIRST_COMPANION_ID ) || find( FIRST_COMPANION_ID )->getCurrentExp() != exp || !companions[ 0 ].visible ||
      companions[ 0 ].nextAction != 4500 || getPartyMgr().getParty( pOwner->getPartyId() )->PartyCount != 3 )
    return false;
  auto next = getExdData().getRow< Excel::ParamGrow >( 1 )->data().NextExp;
  auto before = pThird->getMaxHp();
  pThird->setCurrentExp( next - 1 );
  auto pDistant = find( FIRST_COMPANION_ID );
  pDistant->setPos( start.x + 50.f, start.y, start.z, false );
  auto pSecondMob = std::make_shared< TestEnemy >();
  pSecondMob->setTerritoryId( pOwner->getTerritoryId() );
  pSecondMob->setPos( start, false );
  credit( *pOwner, *pSecondMob );
  if( pThird->getLevel() < 2 || pThird->getMaxHp() == before || pDistant->getCurrentExp() != exp )
    return false;
  logout( *pOwner );
  update( *pOwner, 1600 );
  auto pRestored = find( FIRST_COMPANION_ID + 2 );
  if( !pRestored || pRestored->getLevel() != pThird->getLevel() ||
      pRestored->getCurrentExp() != pThird->getCurrentExp() || pRestored->getMaxHp() != pThird->getMaxHp() )
    return false;
  Logger::info( "Party XP, level-up, stats and reload passed" );
  logout( *pOwner );
  if( pOwner->getPartyId() || find( FIRST_COMPANION_ID ) )
    return false;

  OfflineRoster::Lineup team{};
  for( size_t i = 0; i < team.size(); ++i )
    team[ i ] = { OfflineRoster::starters[ i + 1 ], static_cast< int >( i % 6 ) + 1, true,
                  OfflineRoster::suggestions[ i ] };
  team[ 6 ].name = "K'ara Moon";
  team[ 6 ].role = OfflineRoster::Healer;
  team[ 6 ].distance = 2;
  team[ 6 ].targetRange = OfflineRoster::Max;
  team[ 6 ].rules[ 0 ] = { OfflineRoster::LeaderCritical, OfflineRoster::Heal, true };
  team[ 6 ].rules[ 1 ] = { OfflineRoster::Finish, OfflineRoster::Attack };
  persist( partyFolder + "123.party", OfflineRoster::write( team ) );
  pOwner->m_hp = 25;
  update( *pOwner, 1900 );
  auto& tactics = rosters.at( 123 ).lineup[ 6 ];
  auto pSupport = find( FIRST_COMPANION_ID + 6 );
  if( !pSupport || pSupport->hasAction() )
    return false;
  // A level 1 Arcanist cannot use Physick. Exercise the same gambit at its unlock level.
  pSupport->setLevel( 4 );
  update( *pOwner, 2000 );
  if( !pSupport->hasAction() || pSupport->getCurrentAction()->getId() != 190 ||
      pSupport->getCurrentAction()->getTargetId() != pOwner->getId() ||
      tactics.distance != 2 || tactics.targetRange != OfflineRoster::Max || pOwner->getHp() != 25 ||
      OfflineRoster::decide( tactics, 20, 10, true, true, true ) != OfflineRoster::Heal ||
      OfflineRoster::decide( tactics, 50, 10, true, true, true ) != OfflineRoster::Attack ||
      OfflineRoster::decide( tactics, 50, 80, true, true, true ) != OfflineRoster::Heal ||
      OfflineRoster::decide( tactics, 50, 0, true, false, false ) != OfflineRoster::Wait ||
      OfflineRoster::decide( team[ 1 ], 50, 100, true, true, true ) != OfflineRoster::Guard )
    return false;
  rosters.at( 123 ).companions[ 6 ].cancelCast();
  pSupport->setLevel( 1 );
  pOwner->m_hp = 100;
  auto custom = tactics;
  custom.rules[ 0 ].outsideCombat = false;
  custom.rules[ 1 ] = { OfflineRoster::Always, OfflineRoster::Attack, true };
  if( OfflineRoster::decide( custom, 10, 0, true, false, false ) != OfflineRoster::Wait )
    return false;
  custom.rules[ 2 ] = { OfflineRoster::Always, OfflineRoster::Guard, true };
  if( OfflineRoster::decide( custom, 10, 0, true, false, false ) != OfflineRoster::Guard ||
      OfflineRoster::decide( custom, 10, 0, false, false, false ) != OfflineRoster::Wait )
    return false;
  std::istringstream legacy( "XIVPARTY3\n6 1 1 \"Test Healer\" 0 1 0 0 0 0 0 0\n"
                             "5 2 1 \"Test Archer\" 2 2 2 3 0 0 0 0\n" );
  const auto upgraded = OfflineRoster::read( legacy );
  if( upgraded[ 0 ].rules[ 0 ].action != OfflineRoster::HealParty || !upgraded[ 0 ].rules[ 0 ].outsideCombat ||
      upgraded[ 1 ].rules[ 0 ].action != OfflineRoster::Wait || upgraded[ 1 ].rules[ 0 ].outsideCombat ||
      upgraded[ 1 ].distance != 2 || upgraded[ 1 ].targetRange != OfflineRoster::Mid )
    return false;
  std::istringstream oldHealers( "XIVPARTY5\n6 1 1 \"Test Healer\" 0 0 2 6 1 1 5 0 0 0 0 0\n"
                                 "6 1 1 \"Custom Healer\" 0 0 2 1 1 1 5 0 0 0 0 0\n" );
  const auto healers = OfflineRoster::read( oldHealers );
  std::istringstream saved( OfflineRoster::write( healers ) );
  const auto restoredHealers = OfflineRoster::read( saved );
  if( OfflineRoster::decide( restoredHealers[ 0 ], 100, 100, false, false, false, 69 ) != OfflineRoster::HealParty ||
      OfflineRoster::decide( restoredHealers[ 0 ], 100, 100, false, false, false, 70 ) != OfflineRoster::Wait ||
      OfflineRoster::decide( restoredHealers[ 1 ], 30, 100, false, false, false, 10 ) != OfflineRoster::Heal )
    return false;
  Logger::info( "Role and gambit priority tests passed" );

  auto pFullParty = getPartyMgr().getParty( pOwner->getPartyId() );
  if( !pFullParty || pFullParty->PartyCount != 8 || getPartyMgr().getPartyMembers( *pFullParty ).size() != 8 )
    return false;
  for( size_t i = 0; i < team.size(); ++i )
  {
    auto pMember = find( FIRST_COMPANION_ID + i );
    if( !pMember || pMember->getName() != team[ i ].name ||
        static_cast< int >( pMember->getClass() ) != team[ i ].job || pMember->getLookAt( 0 ) != team[ i ].race ||
        pMember->getLookAt( 4 ) != 2 * team[ i ].race - 1 ||
        !pMember->getModelForSlot( Common::GearModelSlot::ModelBody ) || pMember->getLevel() != 1 ||
        pMember->getCurrentExp() || !rosters.at( 123 ).companions[ i ].visible )
      return false;
  }

  auto pExtra = Entity::make_Player();
  pExtra->setId( FIRST_COMPANION_ID + 7 );
  getPartyMgr().onJoin( *pExtra, *pOwner );
  if( pExtra->getPartyId() || pFullParty->PartyCount != 8 )
    return false;
  handleCommand( *pOwner, "!vparty dismiss 8" );
  handleCommand( *pOwner, "!vparty dismiss Missing Member" );
  handleCommand( *pOwner, "!vparty invalid" );
  if( pFullParty->PartyCount != 8 )
    return false;

  // An unmapped area keeps the roster but must release the old crowd.
  pOwner->setTerritoryId( 0xffffffff );
  update( *pOwner, 2100 );
  if( rosters.at( 123 ).pNavigation || rosters.at( 123 ).companions[ 0 ].visible )
    return false;
  pOwner->setTerritoryId( pZone->getGuId() );
  update( *pOwner, 2200 );
  if( !rosters.at( 123 ).pNavigation || !rosters.at( 123 ).companions[ 0 ].visible )
    return false;
  handleCommand( *pOwner, "!vparty call all" );
  if( pFullParty->PartyCount != 8 )
    return false;
  handleCommand( *pOwner, "!vparty dismiss K'ara Moon" );
  if( find( FIRST_COMPANION_ID + 6 ) || pFullParty->PartyCount != 7 )
    return false;
  handleCommand( *pOwner, "!vparty dismiss all" );
  if( pOwner->getPartyId() || find( FIRST_COMPANION_ID ) || getPartyMgr().getParty( pFullParty->PartyID ) )
    return false;
  auto& chatChannelMgr = Common::Service< Manager::ChatChannelMgr >::ref();
  if( chatChannelMgr.isChannelValid( pFullParty->ChatChannel ) )
    return false;

  for( int cycle = 0; cycle < 10; ++cycle )
  {
    handleCommand( *pOwner, "!vparty call all" );
    update( *pOwner, 2300 + cycle * 300 );
    auto pParty = getPartyMgr().getParty( pOwner->getPartyId() );
    if( !pParty || pParty->PartyCount != 8 || !rosters.at( 123 ).companions[ 6 ].visible )
      return false;
    handleCommand( *pOwner, "!vparty dismiss all" );
    if( chatChannelMgr.isChannelValid( pParty->ChatChannel ) || pOwner->getPartyId() ||
        find( FIRST_COMPANION_ID + 6 ) )
      return false;
  }
  handleCommand( *pOwner, "!vparty call" );
  update( *pOwner, 5300 );
  if( !pOwner->getPartyId() || getPartyMgr().getParty( pOwner->getPartyId() )->PartyCount != 8 ||
      !rosters.at( 123 ).companions[ 6 ].visible || !dismissByName( *pOwner, "K'ara Moon" ) )
    return false;

  auto& roster = rosters.at( 123 );
  auto pWaiting = roster.companions[ 0 ].pActor;
  auto pInn = territoryMgr.getTerritoryByTypeId( 179 );
  if( !pInn || !pWaiting )
    return false;
  for( uint16_t type : { 128, 129, 130, 131, 133, 418, 419 } )
  {
    auto pDistrict = territoryMgr.getTerritoryByTypeId( type );
    if( !pDistrict )
      return false;
    pOwner->setTerritoryId( pDistrict->getGuId() );
    pOwner->setTerritoryTypeId( type );
    update( *pOwner, roster.nextUpdate );
    const auto& point = roster.waitingPoint;
    Logger::info( "Town {} waiting point ({}, {}, {}), visible {}", type, point.x, point.y, point.z,
                  roster.companions[ 0 ].visible );
    if( roster.travel != TravelMode::WaitInTown )
      return false;
  }
  pOwner->setTerritoryId( pCity->getGuId() );
  pOwner->setTerritoryTypeId( pCity->getTerritoryTypeId() );
  update( *pOwner, roster.nextUpdate );
  if( roster.travel != TravelMode::WaitInTown || !roster.companions[ 0 ].visible ||
      Common::Util::distance( pWaiting->getPos(), roster.waitingPoint ) > 7.f )
    return false;
  const auto plaza = roster.waitingPoint;
  pOwner->setPos( plaza.x + 60.f, plaza.y, plaza.z, false );
  for( int i = 0; i < 20; ++i )
  {
    pCity->getNaviProvider()->update( 0.1f );
    update( *pOwner, roster.nextUpdate );
  }
  if( Common::Util::distance( pWaiting->getPos(), plaza ) > 7.f )
    return false;
  Logger::info( "Companions waited in town at ({}, {}, {})", plaza.x, plaza.y, plaza.z );

  pOwner->setTerritoryId( pInn->getGuId() );
  pOwner->setTerritoryTypeId( pInn->getTerritoryTypeId() );
  update( *pOwner, roster.nextUpdate );
  if( roster.travel != TravelMode::StayOutside || roster.pNavigation || roster.companions[ 0 ].visible ||
      pWaiting->getTerritoryId() != pCity->getGuId() || !pOwner->getPartyId() )
    return false;

  // Use a real low-level reward with no inventory or currency changes.
  auto pLeveling = roster.companions[ 1 ].pActor;
  pLeveling->setCurrentExp( next - 1 );
  pOwner->setCurrentExp( 0 );
  Manager::QuestMgr quests;
  uint16_t rewardQuestId = 0;
  for( const auto& [ id, pQuest ] : getExdData().getRows< Excel::Quest >() )
  {
    const auto& data = pQuest->data();
    if( !data.ClassLevel || data.ClassLevel > 5 || !data.Reward.ExpBonus || data.Reward.Gil ||
        std::any_of( std::begin( data.Reward.Item ), std::end( data.Reward.Item ), []( auto item ) { return item != 0; } ) )
      continue;
    rewardQuestId = static_cast< uint16_t >( id );
    if( quests.giveQuestRewards( *pOwner, rewardQuestId, UINT32_MAX ) && pOwner->getCurrentExp() )
      break;
  }
  uint32_t earned = pWaiting->getCurrentExp();
  for( uint8_t level = 1; level < pWaiting->getLevel(); ++level )
    earned += getExdData().getRow< Excel::ParamGrow >( level )->data().NextExp;
  if( !earned || earned != pOwner->getCurrentExp() || pLeveling->getLevel() < 2 )
    return false;
  handleCommand( *pOwner, "!vparty call 7" );
  update( *pOwner, roster.nextUpdate );
  auto pRecalled = find( FIRST_COMPANION_ID + 6 );
  if( !pRecalled || pRecalled->getCurrentExp() || pRecalled->getLevel() != 1 || roster.companions[ 6 ].visible ||
      pRecalled->getTerritoryId() == pInn->getGuId() )
    return false;
  handleCommand( *pOwner, "!vparty dismiss 1" );
  handleCommand( *pOwner, "!vparty call 1" );
  pOwner->setTerritoryId( pZone->getGuId() );
  pOwner->setTerritoryTypeId( pZone->getTerritoryTypeId() );
  pOwner->setPos( start, false );
  update( *pOwner, roster.nextUpdate );
  auto pReturned = find( FIRST_COMPANION_ID );
  if( !pReturned || pReturned->getCurrentExp() != pWaiting->getCurrentExp() ||
      pReturned->getLevel() != pWaiting->getLevel() || !roster.companions[ 0 ].visible ||
      !roster.companions[ 6 ].visible || roster.travel != TravelMode::Follow )
    return false;
  Logger::info( "Private area, called-only quest EXP ({}), persistence and regrouping passed", earned );
  logout( *pOwner );

  // The same quest must pay the Gladiator reward even with different activity rates.
  for( const auto job : { Common::ClassJob::Carpenter, Common::ClassJob::Miner, Common::ClassJob::Botanist,
                          Common::ClassJob::Fisher } )
  {
    pOwner->setClassJob( job );
    pOwner->setLevel( 20 );
    pOwner->setCurrentExp( 0 );
    if( !quests.giveQuestRewards( *pOwner, rewardQuestId, UINT32_MAX ) || pOwner->getCurrentExp() != earned )
      return false;
  }
  pOwner->setClassJob( Common::ClassJob::Gladiator );
  Logger::info( "Quest EXP matched across combat, crafting and gathering jobs ({} EXP)", earned );

  team[ 0 ].job = 1;
  team[ 1 ].active = false;
  team[ 2 ].name = "invalid123";
  team[ 3 ].name = "local test";
  team[ 4 ].race = 7;
  team[ 5 ].name = "edric valmont";
  persist( partyFolder + "123.party", OfflineRoster::write( team ) );
  update( *pOwner, 2500 );
  if( !find( FIRST_COMPANION_ID ) || find( FIRST_COMPANION_ID )->getCurrentExp() != exp ||
      !find( FIRST_COMPANION_ID + 6 ) )
    return false;
  for( int i = 1; i <= 5; ++i )
  {
    if( find( FIRST_COMPANION_ID + i ) )
      return false;
  }
  handleCommand( *pOwner, "!vparty call 2" );
  if( !find( FIRST_COMPANION_ID + 1 ) || getPartyMgr().getParty( pOwner->getPartyId() )->PartyCount != 4 )
    return false;
  handleCommand( *pOwner, "!vparty dismiss" );
  handleCommand( *pOwner, "!vparty call 7" );
  if( !pOwner->getPartyId() || !find( FIRST_COMPANION_ID + 6 ) || find( FIRST_COMPANION_ID ) )
    return false;
  handleCommand( *pOwner, "!vparty dismiss 7" );
  if( pOwner->getPartyId() || find( FIRST_COMPANION_ID + 6 ) )
    return false;
  logout( *pOwner );
  update( *pOwner, 2800 );
  if( !find( FIRST_COMPANION_ID ) || find( FIRST_COMPANION_ID + 1 ) || !find( FIRST_COMPANION_ID + 6 ) )
    return false;

  auto pSynced = find( FIRST_COMPANION_ID );
  const auto startingHp = pSynced->getMaxHp();
  pSynced->setCurrentExp( next - 1 );
  creditQuest( *pOwner, 1 );
  const auto secondLevelHp = pSynced->getMaxHp();
  if( pSynced->getLevel() != 2 || secondLevelHp <= startingHp )
    return false;

  pOwner->setClassJob( Common::ClassJob::Archer );
  pOwner->setLevel( 1 );
  const auto& events = getWorldServer().playerEvents();
  events.classJobUpdated.publish( { *pOwner, Common::ClassJob::Gladiator, Common::ClassJob::Archer } );
  if( pSynced->getLevel() != 1 || pSynced->getMaxHp() != startingHp )
    return false;

  // Level up while capped, then reload from disk with the cap still in effect.
  creditQuest( *pOwner, getExdData().getRow< Excel::ParamGrow >( 2 )->data().NextExp + 7 );
  if( pSynced->getLevel() != 1 || pSynced->getCurrentExp() != 7 )
    return false;
  handleCommand( *pOwner, "!vparty dismiss 1" );
  handleCommand( *pOwner, "!vparty call 1" );
  auto pCapped = find( FIRST_COMPANION_ID );
  if( !pCapped || pCapped == pSynced || pCapped->getLevel() != 1 || pCapped->getMaxHp() != startingHp ||
      pCapped->getCurrentExp() != 7 )
    return false;

  pOwner->setLevel( 2 );
  events.jobLevelChanged.publish( { *pOwner, Common::ClassJob::Archer, 1, 2 } );
  if( pCapped->getLevel() != 2 || pCapped->getMaxHp() != secondLevelHp )
    return false;
  pOwner->setClassJob( Common::ClassJob::Gladiator );
  update( *pOwner, 2900 );
  if( pCapped->getLevel() != 3 || pCapped->getMaxHp() <= secondLevelHp || pCapped->getCurrentExp() != 7 )
    return false;
  Logger::info( "Companion level sync, job changes, stats and earned EXP across recall passed" );

  auto live = rosters.at( 123 ).lineup;
  const auto partyId = pOwner->getPartyId();
  auto saveLive = [ & ] {
    persist( partyFolder + "123.party", OfflineRoster::write( live ) );
    update( *pOwner, rosters.at( 123 ).nextRosterCheck );
  };
  handleCommand( *pOwner, "!vparty dismiss 7" );
  live[ 0 ].role = OfflineRoster::Healer;
  live[ 0 ].rules[ 0 ] = { OfflineRoster::Always, OfflineRoster::Wait };
  live[ 1 ].active = true;
  saveLive();
  const auto& updated = rosters.at( 123 ).lineup[ 0 ];
  if( updated.role != OfflineRoster::Healer || updated.rules[ 0 ].action != OfflineRoster::Wait ||
      find( FIRST_COMPANION_ID ) != pCapped || !find( FIRST_COMPANION_ID + 1 ) || find( FIRST_COMPANION_ID + 6 ) )
    return false;
  live[ 0 ].name = "Alden Vale";
  live[ 0 ].race = 3;
  live[ 1 ].active = false;
  saveLive();
  if( pCapped->getName() != live[ 0 ].name || pCapped->getLookAt( Common::CharaLook::Race ) != 3 ||
      pCapped->getCurrentExp() != 7 || find( FIRST_COMPANION_ID + 1 ) || pOwner->getPartyId() != partyId )
    return false;
  live[ 0 ].job = 6;
  saveLive();
  if( pCapped->getClass() != Common::ClassJob::Conjurer || pCapped->getLevel() != 1 || pCapped->getCurrentExp() )
    return false;
  live[ 0 ].job = 1;
  saveLive();
  if( pCapped->getLevel() != 3 || pCapped->getCurrentExp() != 7 || pOwner->getPartyId() != partyId )
    return false;
  Logger::info( "Live party tactics, reserve, dismissal, profile and job progress passed" );
  logout( *pOwner );

  pOwner->m_characterId = 124;
  update( *pOwner, 3000 );
  bool ok = !pOwner->getPartyId() && !find( FIRST_COMPANION_ID );
  OfflineRoster::Lineup created{};
  created[ 0 ] = { 5, 1, true, "New Companion" };
  OfflineRoster::applyDefaults( created[ 0 ] );
  persist( partyFolder + "124.party", OfflineRoster::write( created ) );
  update( *pOwner, 3500 );
  auto pCreated = find( FIRST_COMPANION_ID );
  if( !pCreated || pCreated->getName() != created[ 0 ].name || pCreated->getLevel() != 1 )
    return false;
  std::istringstream oldTank( "XIVPARTY4\n1 1 1 \"Test Tank\" 1 0 0 5 2 0 5 0 0 0 0 0\n" );
  const auto tank = OfflineRoster::read( oldTank )[ 0 ];
  if( OfflineRoster::decide( tank, 50, 100, true, true, true ) != OfflineRoster::Guard ||
      OfflineRoster::decide( tank, 100, 100, true, true, true ) != OfflineRoster::AutoAttackPartyTarget ||
      OfflineRoster::decide( tank, 100, 100, false, true, true ) != OfflineRoster::AutoAttackPartyTarget ||
      OfflineRoster::decide( tank, 100, 100, false, false, false ) != OfflineRoster::Wait )
    return false;

  // Selecting a neutral enemy must not pull it. Switching engaged targets must not reset the swing timer.
  auto pFirstTarget = std::make_shared< TestEnemy >();
  auto pSecondTarget = std::make_shared< TestEnemy >();
  pFirstTarget->setId( 0x40000001 );
  pSecondTarget->setId( 0x40000002 );
  for( const auto& pTarget : { pFirstTarget, pSecondTarget } )
  {
    pTarget->setTerritoryId( pOwner->getTerritoryId() );
    pTarget->setPos( start, false );
    pOwner->addInRangeActor( pTarget );
    pTarget->addInRangeActor( pOwner );
  }
  const auto& navigation = *rosters.at( 124 ).pNavigation;
  const auto gap = Common::Util::distance( pCreated->getPos(), pFirstTarget->getPos() ) - pFirstTarget->getRadius();
  if( !inActionRange( *pCreated, *pFirstTarget, gap + 0.1f, navigation ) ||
      inActionRange( *pCreated, *pFirstTarget, gap - 0.1f, navigation ) )
    return false;

  // The world loop is not running yet. Deliver the player's deferred action results.
  auto resolveHits = [] {
    auto& taskMgr = Common::Service< Manager::TaskMgr >::ref();
    taskMgr.update( Common::Util::getTimeMs() );
    taskMgr.update( Common::Util::getTimeMs() + 301 );
  };
  pOwner->setTargetId( pFirstTarget->getId() );
  update( *pOwner, 3600 );
  if( pOwner->isInCombat() || pCreated->isAutoattackOn() || pFirstTarget->getHp() != 1000 )
    return false;
  pFirstTarget->hateListAdd( pOwner, 1 );
  update( *pOwner, 3700 );
  if( !pOwner->isInCombat() || !pCreated->isInCombat() || pCreated->getStance() != Common::Stance::Active ||
      pOwner->hasCondition( Common::PlayerCondition::OutOfCombat ) ||
      pCreated->hasCondition( Common::PlayerCondition::OutOfCombat ) )
    return false;
  resolveHits();
  const auto firstHp = pFirstTarget->getHp();
  const auto nextSwing = rosters.at( 124 ).companions[ 0 ].nextSwing;
  if( !pCreated->isAutoattackOn() || firstHp >= 1000 || nextSwing <= 3800 )
    return false;
  pSecondTarget->hateListAdd( pOwner, 1 );
  pOwner->setTargetId( pSecondTarget->getId() );
  update( *pOwner, 3800 );
  if( pCreated->getTargetId() != pSecondTarget->getId() || pSecondTarget->getHp() != 1000 )
    return false;
  auto& eventsMgr = Common::Service< Manager::EventMgr >::ref();
  eventsMgr.eventStart( *pOwner, pOwner->getId(), 0x90001, Event::EventHandler::Talk, 0, 0 );
  eventsMgr.playScene( *pOwner, 0x90001, 1, CONDITION_CUTSCENE );
  const auto pausedAt = pCreated->getPos();
  update( *pOwner, 3900 );
  if( pCreated->isAutoattackOn() || Common::Util::distance( pausedAt, pCreated->getPos() ) > 0.01f ||
      !handleCommand( *pOwner, "!conditions" ) )
    return false;
  eventsMgr.handleReturnEventScene( *pOwner, 0x90001, 1, 0, 0, {} );
  update( *pOwner, nextSwing );
  resolveHits();
  if( !pCreated->isAutoattackOn() || pFirstTarget->getHp() != firstHp || pSecondTarget->getHp() >= 1000 )
    return false;
  Logger::info( "Companion cutscene pause and combat resume passed" );
  pFirstTarget->hateListClear();
  if( !pOwner->isInCombat() )
    return false;
  pSecondTarget->hateListClear();
  update( *pOwner, nextSwing + 100 );
  if( pOwner->isInCombat() || pCreated->isInCombat() || pCreated->getStance() != Common::Stance::Passive ||
      !pOwner->hasCondition( Common::PlayerCondition::OutOfCombat ) ||
      !pCreated->hasCondition( Common::PlayerCondition::OutOfCombat ) ||
      pCreated->isAutoattackOn() || pCreated->getTargetId() != Common::INVALID_GAME_OBJECT_ID64 )
    return false;
  Logger::info( "Party auto-attack target switching, cooldown and disengagement passed" );

  created[ 1 ] = { 6, 1, true, "Test Healer" };
  created[ 2 ] = { 1, 1, true, "Test Tank" };
  created[ 3 ] = { 7, 1, true, "Test Mage" };
  created[ 4 ] = { 26, 1, true, "Test Arcanist" };
  OfflineRoster::applyDefaults( created[ 1 ] );
  OfflineRoster::applyDefaults( created[ 2 ] );
  OfflineRoster::applyDefaults( created[ 3 ] );
  OfflineRoster::applyDefaults( created[ 4 ] );
  persist( partyFolder + "124-1-6.progress", "2 0" );// Cure unlocks at level 2.
  persist( partyFolder + "124.party", OfflineRoster::write( created ) );
  pOwner->setHp( 45 );
  pSecondTarget->hateListAdd( pOwner, 1 );
  update( *pOwner, nextSwing + 1000 );
  auto& group = rosters.at( 124 ).companions;
  auto pHealer = group[ 1 ].pActor;
  auto pTank = group[ 2 ].pActor;
  if( !pHealer || !pTank || !pHealer->hasAction() || !pTank->hasAction() )
  {
    Logger::error( "Party cast start failed: healer {}, tank {}", pHealer && pHealer->hasAction(),
                   pTank && pTank->hasAction() );
    return false;
  }
  auto pHeal = pHealer->getCurrentAction();
  auto pGuard = pTank->getCurrentAction();
  auto pMage = group[ 3 ].pActor;
  auto pArcanist = group[ 4 ].pActor;
  if( !pMage || !pMage->hasAction() || pMage->getCurrentAction()->getId() != 142 ||
      !pArcanist || !pArcanist->hasAction() || pArcanist->getCurrentAction()->getId() != 163 )
    return false;
  auto pBlizzard = pMage->getCurrentAction();
  auto pRuin = pArcanist->getCurrentAction();
  const auto enemyHp = pSecondTarget->getHp();
  const auto healMp = pHealer->getMp();
  const auto castStart = nextSwing + 1000;
  const auto castTime = std::max( pHeal->getCastTime(), pGuard->getCastTime() );
  const auto& cure = pHeal->getActionData()->data();
  Logger::info( "Cure cast {} ms, recast {} ms, guard cast {} ms", pHeal->getCastTime(),
                cure.RecastTime * 100, pGuard->getCastTime() );
  update( *pOwner, castStart + 100 );
  resolveHits();
  if( !castTime || !pHealer->hasCondition( Common::PlayerCondition::Casting ) || pHeal->getId() != 120 ||
      pHealer->getCurrentAction() != pHeal || pOwner->getHp() != 45 || group[ 2 ].shield ||
      pSecondTarget->getHp() != enemyHp ||
      pHealer->getMp() != healMp || group[ 1 ].recasts[ cure.RecastGroup ] != castStart + cure.RecastTime * 100 )
    return false;

  // Action::update uses the server clock, not the synthetic party tick.
  const auto healed = castStart + pHeal->getCastTime() + 120;
  std::this_thread::sleep_for( std::chrono::milliseconds( healed - castStart ) );
  update( *pOwner, healed );
  resolveHits();
  if( pOwner->getHp() <= 45 || pHealer->hasAction() ||
      pHealer->hasCondition( Common::PlayerCondition::Casting ) || pHealer->getMp() >= healMp )
  {
    Logger::error( "Party cast finish failed: owner HP {}, shield {}, healer MP {}/{}", pOwner->getHp(),
                   group[ 2 ].shield, pHealer->getMp(), healMp );
    return false;
  }
  pOwner->resetHp();
  // Stone must wait for Cure's shared recast even after the result has landed.
  const auto beforeRecast = castStart + cure.RecastTime * 100 - 50;
  update( *pOwner, beforeRecast );
  if( beforeRecast < group[ 1 ].nextAction || pHealer->hasAction() )
    return false;
  const auto finished = castStart + castTime + 120;
  std::this_thread::sleep_for( std::chrono::milliseconds( finished - healed ) );
  update( *pOwner, finished );
  resolveHits();
  if( !group[ 2 ].shield || pTank->hasAction() || !pTank->isAutoattackOn() ||
      pBlizzard->getHitChara() != pSecondTarget || pRuin->getHitChara() != pSecondTarget ||
      pSecondTarget->getHp() >= enemyHp || !pSecondTarget->hateListHasActor( pMage ) ||
      !pSecondTarget->hateListHasActor( pArcanist ) ||
      !pHealer->hasAction() || pHealer->getCurrentAction()->getId() != 119 )
    return false;
  auto pStone = pHealer->getCurrentAction();
  const auto beforeInterrupt = pHealer->getMp();
  pSecondTarget->hateListRemove( pOwner );
  update( *pOwner, finished + 600 );
  if( !pStone->isInterrupted() || pHealer->hasAction() || pHealer->getMp() != beforeInterrupt )
    return false;
  pSecondTarget->hateListAdd( pOwner, 1 );
  update( *pOwner, finished + 4000 );
  auto pRetry = pHealer->getCurrentAction();
  if( !pRetry || !dismissByName( *pOwner, pHealer->getName() ) || !pRetry->isInterrupted() || pHealer->hasAction() )
    return false;
  resolveHits();
  pSecondTarget->hateListClear();
  pFirstTarget->clearInRangeSet();
  pSecondTarget->clearInRangeSet();
  Logger::info( "Party cast wind-up, resources, guard, recast and interruption passed" );
  update( *pOwner, finished + 5000 );
  handleCommand( *pOwner, "!vparty gear 1" );
  handleCommand( *pOwner, "!vparty bag 1" );
  auto pRing = group[ 0 ].gear.getEquipped()->getItem( Common::Ring1 );
  auto pOtherRing = group[ 2 ].gear.getEquipped()->getItem( Common::Ring1 );
  if( !pRing || !pOtherRing || pRing->getUId() == pOtherRing->getUId() )
    return false;
  handleCommand( *pOwner, "!vparty equip 1 11 2" );
  if( group[ 0 ].gear.getEquipped()->getItem( Common::Ring2 ) != pRing ||
      group[ 2 ].gear.getEquipped()->getItem( Common::Ring1 ) != pOtherRing )
    return false;
  handleCommand( *pOwner, "!vparty equip 1 auto" );
  if( group[ 0 ].gear.getEquipped()->getItem( Common::Ring1 ) != pRing )
    return false;
  Logger::info( "Companion gear commands and inventory isolation passed" );
  // Launcher edits are preferences, never grants. Defer a pending ring swap
  // until combat ends, then check that a forged item ID cannot add gear.
  Common::OfflineGear::Choices requested;
  requested[ Common::Ring2 ] = { pRing->getId(), 0 };
  requested[ Common::Body ] = { 999999, 0 };
  const auto outfitPath = partyFolder + "124-0.gear-5.outfit";
  auto pBody = group[ 0 ].gear.getEquipped()->getItem( Common::Body );
  pSecondTarget->hateListAdd( pOwner, 1 );
  persist( outfitPath, Common::OfflineGear::write( requested ) );
  update( *pOwner, finished + 5700 );
  if( group[ 0 ].gear.getEquipped()->getItem( Common::Ring1 ) != pRing )
    return false;
  pSecondTarget->hateListRemove( pOwner );
  update( *pOwner, finished + 6400 );
  update( *pOwner, finished + 7100 );
  if( group[ 0 ].gear.getEquipped()->getItem( Common::Ring2 ) != pRing ||
      group[ 0 ].gear.getEquipped()->getItem( Common::Body ) != pBody )
    return false;
  Logger::info( "Launcher gear edits, combat deferral and ownership validation passed" );
  logout( *pOwner );

  // Register a real hostile BNpc so Player::getHateList resolves the same
  // territory entry for attack, healing enmity and dismissal.
  pOwner->m_characterId = 125;
  pOwner->setLevel( 20 );
  pOwner->resetHp();
  OfflineRoster::Lineup combat{};
  combat[ 0 ] = { 1, 1, true, "Combat Tank" };
  combat[ 1 ] = { 6, 1, true, "Combat Healer" };
  OfflineRoster::applyDefaults( combat[ 0 ] );
  OfflineRoster::applyDefaults( combat[ 1 ] );
  combat[ 1 ].rules[ 1 ] = { OfflineRoster::Always, OfflineRoster::Wait };
  persist( partyFolder + "125.party", OfflineRoster::write( combat ) );
  persist( partyFolder + "125-0-1.progress", "20 0" );
  persist( partyFolder + "125-1-6.progress", "20 0" );
  update( *pOwner, 10000 );
  auto pDefender = find( FIRST_COMPANION_ID );
  auto pMedic = find( FIRST_COMPANION_ID + 1 );
  if( !pDefender || !pMedic || pOwner->lookupTargetById( pDefender->getId() ) != pDefender )
    return false;

  auto pInfo = std::make_shared< Common::BNpcCacheEntry >();
  for( uint32_t id = 1; id < 100; ++id )
  {
    auto pBase = getExdData().getRow< Excel::BNpcBase >( id );
    if( pBase && pBase->data().Battalion != Common::Friendly )
    {
      pInfo->BaseId = id;
      break;
    }
  }
  constexpr uint32_t enemyId = 0x4ffffffe;
  if( !pInfo->BaseId || pZone->getActiveBNpcByEntityId( enemyId ) )
    return false;
  pInfo->Level = 20;
  pInfo->x = start.x;
  pInfo->y = start.y;
  pInfo->z = start.z;
  auto pHostile = std::make_shared< Entity::BNpc >( enemyId, pInfo, *pZone, 10000, Common::Enemy );
  pHostile->createSubActors( { "First", "Second" } );
  pZone->pushActor( pHostile );
  if( !testSubActors( *pHostile, *pOwner ) )
    return false;
  pOwner->addInRangeActor( pHostile );
  pHostile->addInRangeActor( pOwner );
  pHostile->setOwner( pExtra );
  if( pHostile->getFirstAttack().type != 1 || pHostile->getFirstAttack().id != pExtra->getId() )
    return false;
  pHostile->setOwner( nullptr );

  // The monster notices the owner, but the tank lands the first hit.
  pHostile->hateListAdd( pOwner, 1 );
  pHostile->onActionHostile( pDefender, 2 );
  static_assert( offsetof( FFXIVIpcFirstAttack, Id ) == 0x08 );
  static_assert( offsetof( FFXIVIpcPlayerSpawn, FirstAttackType ) == 0x7F );
  static_assert( offsetof( FFXIVIpcPlayerSpawn, FirstAttackId ) == 0x80 );
  NpcSpawnPacket claimed( *pHostile, *pOwner );
  if( claimed.data().FirstAttackType != 2 || claimed.data().FirstAttackId != pOwner->getPartyId() ||
      pHostile->hateListGetHighest() != pDefender )
    return false;
  pHostile->hateListRemove( pDefender );
  if( pHostile->getFirstAttack().type != 2 || pHostile->getFirstAttack().id != pOwner->getPartyId() )
    return false;
  pHostile->hateListRemove( pOwner );
  if( pHostile->getFirstAttack().type || pHostile->getFirstAttack().id )
    return false;
  Logger::info( "Companion party claim, spawn and release passed" );
  pOwner->setTargetId( enemyId );
  pHostile->onActionHostile( pOwner, 1 );
  update( *pOwner, 10100 );
  resolveHits();
  if( pHostile->hateListGetHighest() != pDefender || pHostile->getTargetId() != pDefender->getId() ||
      pDefender->getLastComboActionId() != 9 )
  {
    Logger::error( "Tank opener failed, target {}, combo {}, HP {}", pHostile->getTargetId(),
                   pDefender->getLastComboActionId(), pHostile->getHp() );
    return false;
  }
  update( *pOwner, 12800 );
  resolveHits();
  if( pDefender->getLastComboActionId() != 11 )
    return false;
  const auto fullHp = pDefender->getHp();
  pHostile->setLastAttack( 0 );
  pHostile->autoAttack( pHostile->hateListGetHighest() );
  resolveHits();
  if( pDefender->getHp() >= fullHp || pOwner->getHp() != pOwner->getMaxHp() )
    return false;
  Logger::info( "Tank combo, enmity transfer and BNpc auto-attack passed" );

  std::vector< Entity::BNpcPtr > pack;
  for( uint32_t i = 1; i <= 3; ++i )
  {
    auto pAdd = std::make_shared< Entity::BNpc >( enemyId - i, pInfo, *pZone, 10000, Common::Enemy );
    pZone->pushActor( pAdd );
    pOwner->addInRangeActor( pAdd );
    pAdd->addInRangeActor( pOwner );
    if( i < 3 )
      pAdd->onActionHostile( pOwner, 1 );
    pack.push_back( pAdd );
  }
  pDefender->setLevel( 50 );
  uint64_t areaTarget = enemyId;
  const auto area = CompanionCombat::selectAreaAttack( *pDefender, *pHostile, {}, 0, areaTarget );
  if( area != 23 || areaTarget != pDefender->getId() )
  {
    Logger::error( "Tank did not select Circle of Scorn for three engaged targets" );
    return false;
  }
  Common::Service< Manager::ActionMgr >::ref().handleTargetedAction( *pDefender, area, areaTarget, 0 );
  resolveHits();
  pDefender->setLevel( 20 );
  if( pack[ 0 ]->getHp() >= 10000 || pack[ 1 ]->getHp() >= 10000 || pack[ 2 ]->getHp() != 10000 )
    return false;
  for( const auto& pAdd : pack )
  {
    pAdd->hateListClear();
    pAdd->clearInRangeSet();
    pZone->removeActor( pAdd );
  }
  Logger::info( "Companion area attack hit the engaged pack and spared the neutral enemy" );

  const auto tankHp = pDefender->getHp();
  const auto medicHp = pMedic->getHp();
  auto& actionMgr = Common::Service< Manager::ActionMgr >::ref();
  actionMgr.handleTargetedAction( *pHostile, 454, enemyId, 0 );// Vulcan Burst
  if( auto pBurst = pHostile->getCurrentAction() )
  {
    std::this_thread::sleep_for( std::chrono::milliseconds( pBurst->getCastTime() + 100 ) );
    pHostile->Chara::update( Common::Util::getTimeMs() );
  }
  resolveHits();
  if( pDefender->getHp() >= tankHp || pMedic->getHp() >= medicHp || pOwner->getHp() >= pOwner->getMaxHp() )
  {
    Logger::error( "Vulcan Burst failed, leader HP {}, tank {}/{}, healer {}/{}", pOwner->getHp(),
                   pDefender->getHp(), tankHp, pMedic->getHp(), medicHp );
    return false;
  }
  Logger::info( "BNpc area damage to the leader, tank and healer passed" );
  pOwner->resetHp();
  pMedic->resetHp();

  pDefender->setHp( fullHp / 3 );
  update( *pOwner, 13000 );
  auto pCure = pMedic->getCurrentAction();
  if( !pCure || pCure->getId() != 120 || pCure->getTargetId() != pDefender->getId() )
    return false;
  std::this_thread::sleep_for( std::chrono::milliseconds( pCure->getCastTime() + 100 ) );
  update( *pOwner, 15000 );
  resolveHits();
  if( pDefender->getHp() <= fullHp / 3 || !pHostile->hateListHasActor( pMedic ) )
    return false;
  Logger::info( "Companion Cure targeting and healing enmity passed" );

  pDefender->setHp( fullHp / 4 );
  pMedic->setHp( pMedic->getMaxHp() / 3 );
  update( *pOwner, 16000 );
  auto pMedica = pMedic->getCurrentAction();
  if( !pMedica || pMedica->getId() != 124 )
    return false;
  std::this_thread::sleep_for( std::chrono::milliseconds( pMedica->getCastTime() + 100 ) );
  update( *pOwner, 19000 );
  resolveHits();
  if( pDefender->getHp() <= fullHp / 4 || pMedic->getHp() <= pMedic->getMaxHp() / 3 ||
      pMedica->getHitCharas().size() != 3 )
    return false;
  Logger::info( "Medica party snapshot and multi-target healing passed" );

  pHostile->setLastAttack( 0 );
  pHostile->autoAttack( pDefender );
  const auto hpBeforeDismiss = pDefender->getHp();
  if( !dismissByName( *pOwner, pDefender->getName() ) )
    return false;
  if( pHostile->hateListHasActor( pDefender ) || pOwner->lookupTargetById( pDefender->getId() ) ||
      pHostile->getTargetId() == pDefender->getId() )
    return false;
  pOwner->setTargetId( Common::INVALID_GAME_OBJECT_ID64 );
  handleCommand( *pOwner, "!vparty call 1" );
  update( *pOwner, 19100 );
  auto pReplacement = find( FIRST_COMPANION_ID );
  resolveHits();
  if( !pReplacement || pReplacement == pDefender || pDefender->getHp() != hpBeforeDismiss ||
      pReplacement->getHp() != pReplacement->getMaxHp() )
    return false;
  pHostile->onActionHostile( pReplacement, 10000 );
  pReplacement->setHp( 1 );
  pHostile->setLastAttack( 0 );
  pHostile->autoAttack( pReplacement );
  resolveHits();
  pOwner->setLevel( 19 );
  update( *pOwner, 19200 );
  if( pReplacement->isAlive() || pReplacement->getStatus() != Common::ActorStatus::Dead ||
      pHostile->hateListHasActor( pReplacement ) || pMedic->hasAction() || pReplacement->isAutoattackOn() )
    return false;
  Logger::info( "Companion slot reuse, KO and level sync passed" );

  World::Util::ActorFilterBox line( { 1.f, 0.f, 2.f }, { 1.f, 0.f, 0.f }, 4.f, 8.f );
  World::Util::ActorFilterCone cone( {}, { -1.f, 0.f, 0.01f }, -0.5f, 0.5f );
  if( !line.contains( { 7.f, 1.f, 3.f } ) || line.contains( { 7.f, 1.f, 5.f } ) ||
      line.contains( { 0.f, 0.f, 2.f } ) || !cone.contains( { -3.f, 0.f, -0.1f } ) ||
      cone.contains( { 3.f, 0.f, 0.f } ) )
    return false;
  Logger::info( "Oriented line and cone wraparound checks passed" );

  auto& rescue = rosters.at( 125 ).companions[ 1 ];
  rescue.earnedLevel = 28;
  pOwner->setLevel( 28 );
  pOwner->resetHp();
  update( *pOwner, 20000 );
  auto pRaise = pMedic->getCurrentAction();
  if( !pRaise || pRaise->getId() != Action::Resurrection::Raise || pRaise->getCastTime() != 8000 ||
      pRaise->getTargetId() != pReplacement->getId() || pReplacement->isAlive() )
  {
    Logger::error( "Raise did not start at level {}, MP {}, cast {}", pMedic->getLevel(), pMedic->getMp(),
                   pRaise ? pRaise->getId() : 0 );
    return false;
  }
  const auto initialMp = pMedic->getMp();
  auto pEruptionA = pHostile->getSubActor( "First" );
  auto pEruptionB = pHostile->getSubActor( "Second" );
  const auto previous = pMedic->getPos();
  auto adjacent = previous;
  adjacent.x += 4.f;
  if( !actionMgr.handleSubActorAction( *pHostile, *pEruptionA, 733, enemyId, previous ) ||
      !actionMgr.handleSubActorAction( *pHostile, *pEruptionB, 733, enemyId, adjacent ) )
    return false;
  for( uint64_t time = 20100; time <= 22400; time += 100 )
    update( *pOwner, time );
  if( !pRaise->isInterrupted() || pMedic->getMp() != initialMp || pReplacement->isAlive() ||
      pEruptionA->pAction->coversPosition( pMedic->getPos() ) || pEruptionB->pAction->coversPosition( pMedic->getPos() ) )
  {
    Logger::error( "Companion evasion failed, interrupted {}, moved {}, MP {}/{}", pRaise->isInterrupted(),
                   Common::Util::distance( previous, pMedic->getPos() ), pMedic->getMp(), initialMp );
    return false;
  }
  pHostile->cancelSubActors();
  Logger::info( "Companion interrupted Raise and escaped overlapping Eruptions on the navmesh" );
  update( *pOwner, 22600 );
  pRaise = pMedic->getCurrentAction();
  if( !pRaise || pRaise->getId() != Action::Resurrection::Raise )
    return false;
  pRaise->execute();
  pMedic->setCurrentAction( nullptr );
  if( pReplacement->isAlive() || pMedic->getMp() >= initialMp )
    return false;
  resolveHits();
  if( !pReplacement->isAlive() || pReplacement->getStatus() != Common::ActorStatus::Idle ||
      pReplacement->getHp() != pReplacement->getMaxHp() / 4 ||
      !pReplacement->hasStatusEffect( Action::Resurrection::Weakness ) ||
      Action::Resurrection::accept( *pReplacement ) )
    return false;
  Logger::info( "Companion Raise level, recast, deferred revival and weakness passed" );

  pReplacement->resetHp();
  pMedic->resetMp();
  // Exercise an instant spell through the same status and integrity path as a player.
  pMedic->setTargetId( enemyId );
  actionMgr.handleTargetedAction( *pMedic, 121, enemyId, 0 );
  resolveHits();
  if( CompanionCombat::needsRefresh( *pHostile, pMedic->getId(), 143 ) ||
      !CompanionCombat::needsRefresh( *pHostile, pReplacement->getId(), 143 ) ||
      CompanionCombat::selectAttack( *pMedic, *pHostile, {}, 0 ) == 121 )
  {
    Logger::error( "Aero failed to advance the companion rotation" );
    return false;
  }
  pHostile->removeSingleStatusEffectById( 143 );
  Logger::info( "Companion rotation recognized a caster-specific damage-over-time effect" );

  // Adding a status recalculates stats, so the simulated owner needs a real equipment container.
  CompanionGear ownerGear;
  if( !ownerGear.load( partyFolder + "owner-gear", 125, 0 ) )
    return false;
  pOwner->m_customize[ Common::CharaLook::Race ] = 1;
  pOwner->m_customize[ Common::CharaLook::Gender ] = 0;
  pOwner->m_customize[ Common::CharaLook::Tribe ] = 1;
  refreshStats( *pOwner, ownerGear );
  pOwner->die();
  if( Action::Resurrection::accept( *pOwner ) )
    return false;
  update( *pOwner, 26000 );
  auto pRescue = pMedic->getCurrentAction();
  if( !pRescue || pRescue->getId() != Action::Resurrection::Raise || pRescue->getTargetId() != pOwner->getId() )
  {
    Logger::error( "No raise for KO leader, healer cast {}", pRescue ? pRescue->getId() : 0 );
    return false;
  }
  pRescue->execute();
  pMedic->setCurrentAction( nullptr );
  resolveHits();
  if( pOwner->isAlive() || !pOwner->hasStatusEffect( Action::Resurrection::PendingRaise ) ||
      !handleCommand( *pOwner, "!vparty raise" ) || !pOwner->isAlive() || Action::Resurrection::accept( *pOwner ) )
    return false;
  pOwner->removeSingleStatusEffectById( Action::Resurrection::Weakness );
  Logger::info( "Companion rescue of KO leader and single-use raise offer passed" );
  logout( *pOwner );
  if( pHostile->getHateList().size() != 1 || pHostile->hateListGetHighest() != pOwner )
    return false;
  pHostile->hateListClear();
  pHostile->clearInRangeSet();
  pOwner->clearInRangeSet();
  pZone->removeActor( pHostile );
  Logger::info( "Companion dismissal, delayed hit and logout enmity cleanup passed" );

  for( int id = 1; id <= static_cast< int >( Common::ClassJob::Astrologian ); ++id )
  {
    if( !isCombat( id ) )
      continue;
    auto pTest = Entity::make_Player();
    pTest->m_customize[ Common::CharaLook::Race ] = 1;
    pTest->m_customize[ Common::CharaLook::Gender ] = 0;
    pTest->m_customize[ Common::CharaLook::Tribe ] = 1;
    pTest->setClassJob( static_cast< Common::ClassJob >( id ) );
    CompanionGear gear;
    auto path = partyFolder + "gear-" + std::to_string( id );
    if( !gear.load( path, 125, 0 ) )
      return false;
    for( int level : { 1, 10, 30, 50, 60 } )
    {
      pTest->setLevel( level );
      refreshStats( *pTest, gear );
      pTest->setTp( 1000 );
      const auto skill = CompanionCombat::selectAttack( *pTest, *pHostile, {}, 0 );
      auto pAction = getExdData().getRow< Excel::Action >( skill );
      if( !skill || !pAction || pAction->data().Level > level || pAction->data().ComboParent ||
          !Action::ActionLut::validEntryExists( skill ) ||
          CompanionCombat::ready( *pTest, skill, { { pAction->data().RecastGroup, 1000 } }, 500 ) )
      {
        Logger::error( "Rotation opener {} invalid for job {} at level {}", skill, id, level );
        return false;
      }
      auto pWeapon = pTest->getEquippedWeapon();
      if( !pWeapon || !pWeapon->getModelId1() || !pWeapon->getDelay() || !pWeapon->getWeaponDmg() )
      {
        Logger::error( "Missing companion weapon for job {} level {}", id, level );
        return false;
      }
      std::set< uint64_t > ids;
      for( int slot = Common::MainHand; slot <= Common::SoulCrystal; ++slot )
      {
        auto pItem = gear.getEquipped()->getItem( slot );
        bool required = true;
        if( slot == Common::OffHand )
          required = pWeapon->getSlot() == Common::CharaMainHand;
        if( slot == Common::SoulCrystal )
          required = getExdData().getRow< Excel::ClassJob >( id )->data().JobCrystalItemId != 0;
        if( required != static_cast< bool >( pItem ) || ( pItem && !ids.insert( pItem->getUId() ).second ) )
        {
          Logger::error( "Invalid gear for job {} level {} slot {} weapon {}", id, level, slot, pWeapon->getId() );
          return false;
        }
      }
      for( const auto& [ slot, pItem ] : gear.getBag()->getItemMap() )
      {
        if( !ids.insert( pItem->getUId() ).second )
          return false;
      }
      if( level == 60 && ( !gear.getBag()->getEntryCount() || pTest->getItemLevel() < 50 ) )
      {
        Logger::error( "Missing upgrades for job {} average item level {}", id, pTest->getItemLevel() );
        return false;
      }
    }

    if( pTest->getClass() == Common::ClassJob::Dragoon )
    {
      pTest->setLastComboActionId( 75 );
      if( CompanionCombat::selectAttack( *pTest, *pHostile, {}, 0 ) != 78 )
        return false;
      pTest->setLastComboActionId( 78 );
      if( CompanionCombat::selectAttack( *pTest, *pHostile, {}, 0 ) != 84 )
        return false;
    }
    if( id == static_cast< int >( Common::ClassJob::Whitemage ) )
    {
      auto mp = pTest->getMaxMp();
      auto healing = pTest->getStatValue( Common::BaseParam::HealingMagicPotency );
      auto piety = pTest->getBonusStat( Common::BaseParam::Piety );
      for( int slot = Common::Head; slot <= Common::Ring2; ++slot )
        gear.getEquipped()->removeItem( slot, false );
      pTest->calculateStats();
      Logger::info( "White mage gear MP {}/{}, piety bonus {}/{}, healing potency {}/{}", mp, pTest->getMaxMp(),
                    piety, pTest->getBonusStat( Common::BaseParam::Piety ), healing,
                    pTest->getStatValue( Common::BaseParam::HealingMagicPotency ) );
      if( mp <= pTest->getMaxMp() || healing <= pTest->getStatValue( Common::BaseParam::HealingMagicPotency ) ||
          piety <= pTest->getBonusStat( Common::BaseParam::Piety ) )
        return false;
    }
    if( id != static_cast< int >( Common::ClassJob::Gladiator ) )
      continue;
    auto pUpgrade = pTest->getEquippedWeapon();
    auto hp = pTest->getMaxHp();
    auto defense = pTest->getStatValue( Common::BaseParam::Defense );
    auto vitality = pTest->getBonusStat( Common::BaseParam::Vitality );
    gear.getEquipped()->removeItem( Common::Body, false );
    pTest->calculateStats();
    if( hp <= pTest->getMaxHp() || defense <= pTest->getStatValue( Common::BaseParam::Defense ) ||
        vitality <= pTest->getBonusStat( Common::BaseParam::Vitality ) )
    {
      Logger::error( "Companion armour did not affect HP, defence and vitality" );
      return false;
    }
    if( !gear.select( *pTest, 1, false ) )
      return false;
    refreshStats( *pTest, gear, false );
    auto pStarter = pTest->getEquippedWeapon();
    CompanionGear restored;
    if( pStarter->getId() == pUpgrade->getId() || !restored.load( path, 125, 0 ) )
      return false;
    refreshStats( *pTest, restored );
    if( pTest->getEquippedWeapon()->getUId() != pStarter->getUId() || !restored.select( *pTest, 0, false ) )
      return false;
    refreshStats( *pTest, restored );
    if( pTest->getEquippedWeapon()->getUId() != pUpgrade->getUId() || hp != pTest->getMaxHp() )
      return false;
    pTest->setLevel( 1 );
    refreshStats( *pTest, restored );
    if( pTest->getEquippedWeapon()->getUId() != pStarter->getUId() || pTest->getMaxHp() >= hp )
      return false;
  }
  Logger::info( "All companion job rotations, gear slots, stats, inventory, upgrades, sync and saved outfits passed" );

  // Sample the real Attack action, including its critical hits and random damage roll.
  for( const auto [ level, base ] : { std::pair{ 1, 4.5f }, { 20, 22.5f }, { 46, 123.75f },
                                     { 48, 139.5f }, { 60, 483.75f } } )
  {
    auto pEnemy = std::make_shared< TestEnemy >( level );
    pEnemy->setTerritoryId( pZone->getGuId() );
    pEnemy->calculateStats();
    Action::Action attack( pEnemy, 7, 0 );
    if( !attack.init() )
      return false;
    auto total = 0u;
    for( size_t i = 0; i < 100; ++i )
    {
      const auto hit = attack.calcDamage( Math::CalcStats::AUTO_ATTACK_POTENCY );
      const auto critical = hit.second == Common::CalcResultType::TypeCriticalDamageHp;
      const auto expected = critical ? base * Math::CalcStats::criticalHitBonus( *pEnemy ) : base;
      if( hit.first < std::floor( expected * 0.95f ) || hit.first > std::floor( expected * 1.05f ) )
      {
        Logger::error( "Unexpected level {} hit {} for base {} (critical {})", level, hit.first, base, critical );
        return false;
      }
      total += hit.first;
    }
    Logger::info( "Level {} BNpc mean raw damage per swing {}", level, total / 100.f );
  }
  auto pUnarmoured = Entity::make_Player();
  pUnarmoured->setClassJob( Common::ClassJob::Gladiator );
  auto pSprite = std::make_shared< TestEnemy >( 58 );
  pUnarmoured->setStatValue( Common::BaseParam::Defense, 0 );
  pUnarmoured->setStatValue( Common::BaseParam::MagicDefense, 0 );
  for( const auto [ level, expected ] : { std::pair{ 60, 200 }, { 57, 200 }, { 56, 225 }, { 55, 240 },
                                          { 54, 265 }, { 53, 300 }, { 52, 345 }, { 51, 400 }, { 50, 400 } } )
  {
    pUnarmoured->setLevel( level );
    if( Math::CalcStats::calcBNpcDamageTaken( *pSprite, *pUnarmoured, 200, 5 ) != expected )
      return false;
  }
  pUnarmoured->setStatValue( Common::BaseParam::Defense, 681 );
  if( Math::CalcStats::calcBNpcDamageTaken( *pSprite, *pUnarmoured, 200, 1 ) != 284 ||
      Math::CalcStats::calcBNpcDamageTaken( *pSprite, *pUnarmoured, 200, 5 ) != 400 )
    return false;
  Logger::info( "BNpc action damage, level correction and armour passed" );
  playerMgr.m_playerMapById.erase( pOwner->getId() );
  partyFolder = original;
  return ok;
}
