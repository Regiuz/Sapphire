#include "Dungeon.h"
#include "InstanceContent.h"

#include <Actor/BNpc.h>
#include <Actor/EventObject.h>
#include <Actor/Player.h>
#include <Encounter/Encounter.h>
#include <StatusEffect/StatusEffect.h>
#include <Util/UtilMath.h>

#include <array>

namespace Sapphire::World
{
  namespace
  {
    constexpr uint32_t Doom = 210;
    constexpr std::array< const char*, 3 > Tiles{ "PurificationWest", "PurificationSouth", "PurificationEast" };
    constexpr std::array< const char*, 3 > JurorPanels{ "JurorWest", "JurorSouth", "JurorNorth" };
    constexpr std::array< const char*, 4 > Verges{ "VergeNW", "VergeNE", "VergeSW", "VergeSE" };

    struct Plate
    {
      const char* fight;
      const char* panel;
      uint32_t head;
      const char* sideDoor;
    };
    constexpr Plate Plates[] = {
      { "FirstSeal", "FirstPanel", 4002765, nullptr },
      { "FruitSeal", "FruitPanel", 4002776, "Sealeddoor_1" },
      { "FlameSeal", "FlamePanel", 4002777, "Sealeddoor_2" },
      { "WealthSeal", "WealthPanel", 4002824, nullptr },
      { "AetherSeal", "AetherPanel", 4002827, nullptr }
    };

    struct Relic
    {
      const char* name;
      const char* pedestal;
      const char* door;
    };
    constexpr Relic Relics[] = {
      { "TheHelmofMight", "Stonepedestal_3", "DoortotheVaultofSteel" },
      { "TheGemofAffluence", "Stonepedestal_2", "DoortotheVaultofWealth" },
      { "TheFlameofMagic", "Stonepedestal", "DoortotheVaultofAether" },
      { "TheFruitofKnowledge", "Stonepedestal_1", "DoortotheVaultofSecrets" }
    };

    bool onPanel( const Common::Vector3& actor, const Common::Vector3& panel, float radius = 3.f )
    {
      auto delta = actor - panel;
      return std::abs( delta.y ) < 5.f && delta.x * delta.x + delta.z * delta.z <= radius * radius;
    }
  }

  void Dungeon::openGate( const std::string& name )
  {
    auto gate = m_instance.getEObjByName( name );
    gate->setCollisionEnabled( false );
    gate->setHidden( true );
    m_completed.insert( name );
  }

  void Dungeon::initObjectives()
  {
    if( m_instance.getInstanceContentId() != 9 )
      return;

    for( const auto& relic : Relics )
    {
      auto door = m_instance.getEObjByName( relic.door );
      door->setHidden( false );
      door->setCollisionEnabled( true );
      m_instance.getEObjByName( relic.name )->setHidden( false );
      m_instance.getEObjByName( relic.pedestal )->setHidden( false );
    }
    for( auto name : { "Sealeddoor_1", "Sealeddoor_2", "RewardDoor" } )
    {
      auto door = m_instance.getEObjByName( name );
      door->setHidden( false );
      door->setCollisionEnabled( true );
    }
    for( auto name : Tiles )
      m_instance.getEObjByName( name )->setHidden( true );
    for( auto name : JurorPanels )
      m_instance.getEObjByName( name )->setHidden( true );
    for( auto name : Verges )
      m_instance.getEObjByName( name )->setHidden( true );
    for( auto name : { "Leftpan", "Rightpan" } )
      m_instance.getEObjByName( name )->setHidden( false );
    for( auto name : { "Leftpan_1", "Rightpan_1", "unknown_5", "unknown_6" } )
      m_instance.getEObjByName( name )->setHidden( true );
  }

  void Dungeon::applyDoom( Entity::CharaPtr source, Entity::CharaPtr target )
  {
    if( m_instance.getInstanceContentId() != 9 || !source || !target || !target->isPlayer() ||
        !target->isAlive() || target->getTerritoryId() != m_instance.getGuId() )
      return;
    if( !m_doomDeadline )
    {
      m_doomDeadline = m_tickCount + 10000;
      auto tile = m_instance.getEObjByName( Tiles[ m_tile ] );
      tile->setHidden( false );
      tile->setState( 5 );
      m_partyDestination = tile->getPos();
    }
    if( target->hasStatusEffect( Doom ) )
      return;
    // Keep the icon through the last server tick so we can resolve death or cleansing once.
    target->addStatusEffect( StatusEffect::make_StatusEffect( Doom, source, target, 11000, 3000 ) );
    m_doomed.push_back( target );
  }

  void Dungeon::updateDoom( uint64_t now )
  {
    auto tile = m_instance.getEObjByName( Tiles[ m_tile ] );
    auto fight = m_instance.getEncounter( "Teratotaur" );
    const bool active = fight && fight->getStatus() == Encounter::EncounterStatus::ACTIVE;
    for( auto it = m_doomed.begin(); it != m_doomed.end(); )
    {
      auto target = it->lock();
      if( target && target->hasStatusEffect( Doom ) )
      {
        const bool cleanse = !active || !target->isAlive() || target->getTerritoryId() != m_instance.getGuId() ||
                             onPanel( target->getPos(), tile->getPos() );
        if( !cleanse && now < m_doomDeadline )
        {
          ++it;
          continue;
        }
        target->removeSingleStatusEffectById( Doom );
        if( !cleanse )
          target->die();
      }
      it = m_doomed.erase( it );
    }
    if( m_doomed.empty() )
    {
      tile->setHidden( true );
      m_tile = ( m_tile + 1 ) % Tiles.size();
      m_doomDeadline = 0;
      m_partyDestination.reset();
    }
  }

  void Dungeon::updateQarn( const std::string& key, uint64_t now )
  {
    auto fight = m_instance.getEncounter( key );
    for( const auto& plate : Plates )
    {
      if( key != plate.fight )
        continue;
      auto head = fight->getBNpc( plate.head );
      auto panel = m_instance.getEObjByName( plate.panel );
      if( !head )
        return;
      const bool aligned = onPanel( head->getPos(), panel->getPos(), 3.8f );
      if( !head->isAlive() )
      {
        if( !aligned )
        {
          fight->reset();
          panel->setHidden( false );
          return;
        }
        panel->setHidden( true );
        if( plate.sideDoor )
          openGate( plate.sideDoor );
      }
      else
      {
        if( aligned != !!panel->getPermissionInvisibility() )
          panel->setHidden( aligned );
        if( head->hateListGetHighest() )
          m_partyDestination = panel->getPos();
        else if( m_partyDestination && onPanel( *m_partyDestination, panel->getPos() ) )
          m_partyDestination.reset();
      }
      return;
    }

    if( key == "Adjudicator" )
    {
      auto juror = fight->getBNpc( 4003480 );
      if( juror && !juror->isAlive() )
      {
        bool sealed = false;
        for( auto name : JurorPanels )
          sealed |= onPanel( juror->getPos(), m_instance.getEObjByName( name )->getPos(), 3.8f );
        if( !sealed )
          juror = fight->spawnParticipant( 4003480 );
      }
      for( auto name : JurorPanels )
      {
        auto panel = m_instance.getEObjByName( name );
        const bool active = juror && juror->isAlive();
        if( active == !!panel->getPermissionInvisibility() )
          panel->setHidden( !active );
      }
      if( juror && juror->isAlive() )
        m_partyDestination = m_instance.getEObjByName( "JurorSouth" )->getPos();
      else
        m_partyDestination.reset();

      constexpr uint32_t layouts[]{ 4323645, 4323648, 4323653, 4323654 };
      for( size_t i = 0; i < Verges.size(); ++i )
      {
        auto npc = fight->getBNpc( layouts[ i ] );
        auto field = m_instance.getEObjByName( Verges[ i ] );
        const bool active = npc && npc->isAlive();
        if( active == !!field->getPermissionInvisibility() )
        {
          field->setHidden( !active );
          if( active )
            field->setState( 5 );
        }
      }
    }
  }

  bool Dungeon::interactObjective( Entity::Player& player, Entity::EventObject& object )
  {
    const auto& name = object.getName();
    const auto content = m_instance.getInstanceContentId();
    if( content == 9 )
    {
      for( const auto& relic : Relics )
      {
        if( name == relic.name )
        {
          if( ( name == "TheFlameofMagic" && !m_completed.count( "Sealeddoor_2" ) ) ||
              ( name == "TheFruitofKnowledge" && !m_completed.count( "Sealeddoor_1" ) ) )
            return true;
          m_completed.insert( name );
          object.setHidden( true );
          return true;
        }
        if( name == relic.pedestal )
        {
          if( m_completed.count( relic.name ) )
          {
            object.setHidden( true );
            openGate( relic.door );
          }
          return true;
        }
      }
      if( name == "Leftpan" || name == "Rightpan" )
      {
        if( m_completed.count( name == "Leftpan" ? "TheFlameofMagic" : "TheFruitofKnowledge" ) )
        {
          m_completed.insert( name );
          object.setHidden( true );
          m_instance.getEObjByName( name + "_1" )->setHidden( false );
        }
        return true;
      }
      if( name == "TheScalesofJudgment" && m_completed.count( "Leftpan" ) && m_completed.count( "Rightpan" ) &&
          !m_steps[ m_step ].objects.empty() )
        openGate( "RewardDoor" );
      return false;
    }
    if( content == 10004 && name == "Herbpatch" )
    {
      auto fight = m_instance.getEncounter( "GilTurtle" );
      auto turtle = fight->getBNpc( 3538835 );
      auto sprite = fight->getBNpc( 4098240 );
      if( turtle && turtle->isAlive() && turtle->getHpPercent() <= 25 && sprite && !sprite->isAlive() &&
          onPanel( turtle->getPos(), object.getPos(), 12.f ) )
      {
        for( uint32_t layout = 3538837; layout <= 3538842; ++layout )
          if( auto raider = fight->getBNpc( layout ); raider && raider->isAlive() )
            return true;
        object.setHidden( true );
        fight->setStatus( Encounter::EncounterStatus::SUCCESS );
        fight->removeBNpcs( true );
      }
      return true;
    }
    return false;
  }

  void Dungeon::updateObjectives( const std::string& key, uint64_t now )
  {
    const auto content = m_instance.getInstanceContentId();
    if( content == 9 )
      updateQarn( key, now );
    if( content == 10004 && key == "GilTurtle" )
    {
      auto fight = m_instance.getEncounter( key );
      auto turtle = fight->getBNpc( 3538835 );
      auto sprite = fight->getBNpc( 4098240 );
      if( turtle && turtle->getHpPercent() <= 25 && sprite && !sprite->isAlive() )
        m_partyDestination = m_instance.getEObjByName( "Herbpatch" )->getPos();
      else
        m_partyDestination.reset();
    }
  }
}
