#pragma once

#include <cstdint>
#include <unordered_map>
#include <vector>
#include "Common.h"
#include "Service.h"

namespace Sapphire::World::Action
{
  struct GroundAOE
  {
    uint16_t vfxId;
    uint16_t actionId;
    float radius;
    Common::GroundAOEType aoeType;
  };

  struct StatusModifier
  {
    Common::ParamModifier modifier;
    int32_t value;
  };

  struct StatusEntry
  {
    uint16_t id;
    uint32_t duration;
    uint32_t maxDuration;
    uint8_t statusRefreshPolicy;
    uint32_t flag;
    std::vector< StatusModifier > modifiers;
    GroundAOE groundAOE{};
    uint8_t chance{ 100 };
    bool requiresHit{};
    std::vector< uint32_t > replaces;
  };

  struct StatusEffect
  {
    std::vector< StatusEntry > caster;
    std::vector< StatusEntry > target;
  };

  struct ActionEntry
  {
    uint16_t potency;
    uint16_t comboPotency;
    uint16_t flankPotency;
    uint16_t frontPotency;
    uint16_t rearPotency;
    uint16_t curePotency;
    uint16_t restoreMPPercentage;
    std::vector< uint32_t > nextCombo;
    Common::TargetFilter targetFilter;
    float aggroModifier;
    StatusEffect statuses;
    uint16_t potencyStatus{};
    uint16_t enhancedPotency{};
    bool cleanse{};
    bool interruptCast{};
    uint16_t knockback{};
    bool selfDestruct{};
    bool drawIn{};
    bool drain{};
    uint16_t restoreTP{};

    bool isValid() const;
  };

  class ActionLut
  {
  public:
    using Lut = std::unordered_map< uint16_t, ActionEntry >;

    static bool validEntryExists( uint16_t actionId );

    static const ActionEntry& getEntry( uint16_t actionId );

    // Process-wide accessor through the Service locator
    static Lut& lut()
    {
      if( Sapphire::Common::Service< Lut >::empty() )
        Sapphire::Common::Service< Lut >::set< Lut >();
      return Sapphire::Common::Service< Lut >::ref();
    }
  };

  Sapphire::Common::StatusRefreshPolicy getStatusRefreshPolicy( uint8_t statusRefreshPolicy, bool sameSource );
}
