#pragma once

#include <ScriptObject.h>
#include <Territory/Dungeon.h>
#include <Territory/InstanceContent.h>
#include <Actor/BNpc.h>
#include <Actor/EventObject.h>
#include <Encounter/Encounter.h>
#include <Logging/Logger.h>

namespace Sapphire
{
  class NavelTrial : public ScriptAPI::InstanceContentScript
  {
    const char* m_route;

    // The six director bits select phase 1, 2, 3, 4, 5 and a second copy
    // of the combined outer rim. Keep only the individual meshes active.
    static constexpr uint8_t Intact = 0x20;
    static constexpr uint8_t FirstBreak = Intact | 0x03;
    static constexpr uint8_t SecondBreak = FirstBreak | 0x04;
    static constexpr uint8_t ThirdBreak = SecondBreak | 0x08;

    static constexpr uint16_t WeightOfAWhisper = 157;
    static constexpr uint16_t WeightOfHisWill = 158;
    static constexpr uint16_t WeightOfTheWorld = 159;
    static constexpr uint16_t Heartless = 160;
    static constexpr uint16_t UnderTheWeight = 156;

    static uint16_t phaseMusic( const World::Encounter::Encounter& fight, uint8_t pending, bool hard )
    {
      // The next track fades in during the Geocrush warning. Normal goes
      // straight from the first break to the heart on the second jump.
      if( pending == Intact )
        return WeightOfAWhisper;
      if( pending == FirstBreak )
        return WeightOfHisWill;
      if( hard && pending == SecondBreak )
        return WeightOfTheWorld;

      // Keep Heartless through the jump and landing after the heart breaks.
      // Titan becomes targetable again as he starts Earthen Fury.
      auto titan = fight.getBNpc( hard ? 4145873 : 4039257 );
      if( titan && titan->getPartStates()[ 0 ] == static_cast< uint8_t >( Entity::BNpc::PartState::Broken ) &&
          !titan->hasFlag( Entity::Untargetable ) )
        return UnderTheWeight;
      return Heartless;
    }

    static void setMusic( InstanceContent& instance, uint16_t track )
    {
      if( instance.getCurrentBGM() != track )
        instance.setCurrentBGM( track );
    }

    static uint8_t floorMask( float radius )
    {
      if( !radius )
        return Intact;
      if( radius == 23.f )
        return FirstBreak;
      if( radius == 20.f )
        return SecondBreak;
      return ThirdBreak;
    }

    static void setPlatform( InstanceContent& instance, uint8_t hidden, uint8_t warning )
    {
      if( instance.getDirectorVar( 0 ) == hidden && instance.getDirectorVar( 1 ) == warning )
        return;

      // Send both masks together. The client handles collision, debris and
      // mesh removal on each change to the hidden floor bits.
      instance.setDirectorVar( 0, hidden );
      instance.setVar( 1, warning );
      Logger::info( "The Navel floor mask {:#04x}, warning mask {:#04x}", hidden, warning );
    }

  protected:
    NavelTrial( uint32_t id, const char* route ) : InstanceContentScript( id ), m_route( route )
    { }

  public:
    void onInit( InstanceContent& instance ) override
    {
      Entity::EventObjectPtr pEObj;

      pEObj = instance.addEObj( "Entrance", 2000182, 4236868, 4236873, 5, { 0.000000f, 0.000000f, 24.000000f }, 1.000000f, 0.000000f, 0 );
      // States -> vf_lock_on (id: 11) vf_lock_of (id: 12)
      pEObj->addCollisionBox( { 0.000000, 2.000000, 21.000000 }, -0.000000, 1.300000, 4.000000, 0.250000 );
      pEObj->addCollisionBox( { 0.009802, 2.000000, 27.000000 }, -0.000000, 1.300000, 4.000000, 0.250000 );
      pEObj->addCollisionBox( { 3.000000, 2.000000, 24.003891 }, -1.570451, 1.300000, 4.000000, 0.250000 );
      pEObj->addCollisionBox( { -3.000000, 2.000000, 24.010977 }, -1.570451, 1.300000, 4.000000, 0.250000 );
      pEObj->addCollisionBox( { -2.100000, 2.000000, 21.900000 }, -0.785398, 1.400000, 4.000000, 0.250000 );
      pEObj->addCollisionBox( { 2.100000, 2.000000, 26.100000 }, -0.785398, 1.400000, 4.000000, 0.250000 );
      pEObj->addCollisionBox( { 2.100000, 2.000000, 21.900000 }, 0.785398, 1.400000, 4.000000, 0.250000 );
      pEObj->addCollisionBox( { -2.100000, 2.000000, 26.100000 }, 0.785398, 1.400000, 4.000000, 0.250000 );

      pEObj = instance.addEObj( "Exit", 2000139, 0, 4236883, 4, { 0.000000f, 0.000000f, -10.000000f }, 1.000000f, 0.000000f, 0 );

      instance.getDungeon().load( m_route );
      setPlatform( instance, Intact, 0 );
    }

    void onUpdate( InstanceContent& instance, uint64_t ) override
    {
      auto fight = instance.getEncounter( "Titan" );
      if( !fight || fight->getStatus() == World::Encounter::EncounterStatus::SUCCESS )
        return;
      // Warn only for meshes that will disappear on the next landing.
      // The heart jump keeps the current floor and shows no ring.
      const auto hidden = floorMask( fight->getPlatformRadius() );
      const auto pending = floorMask( fight->getSafeRadius() );
      setPlatform( instance, hidden, pending & ~hidden );
      setMusic( instance, phaseMusic( *fight, pending, instance.getInstanceContentId() == 20005 ) );
    }

    void onReset( InstanceContent& instance ) override
    {
      setPlatform( instance, Intact, 0 );
      setMusic( instance, WeightOfAWhisper );
    }

    void onTalk( InstanceContent& instance, Entity::Player& player, Entity::EventObject& eobj, uint32_t eventId ) override
    {
      instance.getDungeon().interact( player, eobj );
    }
  };
}
