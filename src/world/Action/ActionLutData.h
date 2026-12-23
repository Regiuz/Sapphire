#include "ActionLut.h"
#include "Common.h"
#include <nlohmann/json.hpp>

namespace Sapphire::World::Action
{
  class ActionLutData
  {
    public:
      static bool cacheActions();
      static bool reloadActions();

      static std::unordered_map< std::string, Common::ParamModifier > m_modifierStringMap;
  };

  inline void from_json( const nlohmann::json& j, GroundAOE& groundAOE )
  {
    groundAOE.vfxId = j.at( "vfxId" );
    groundAOE.aoeType = j.at( "aoeType" );
  }

  inline void from_json( const nlohmann::json& j, StatusModifier& statusModifier )
  {
    auto stringKey = j.at( "modifier" ).get< std::string >();
    j.at( "value" ).get_to( statusModifier.value );

    auto enumKey = ActionLutData::m_modifierStringMap.find( stringKey );
    if( enumKey != ActionLutData::m_modifierStringMap.end() )
    {
      statusModifier.modifier = enumKey->second;
    }
    else
    {
      statusModifier.modifier = Common::ParamModifier::None;
    }
  }

  inline void from_json( const nlohmann::json& j, StatusEntry& statusEntry )
  {
    j.at( "id" ).get_to( statusEntry.id );
    j.at( "duration" ).get_to( statusEntry.duration );
    if( j.contains( "chance" ) )
    {
      const auto& chance = j.at( "chance" );
      if( !chance.is_number_integer() || chance < 0 || chance > 100 )
        throw std::runtime_error( "Status chance must be an integer between 0 and 100" );
      chance.get_to( statusEntry.chance );
    }
    statusEntry.requiresHit = j.value( "requiresHit", false );
    if( j.contains( "replaces" ) )
      j.at( "replaces" ).get_to( statusEntry.replaces );
    if( j.contains( "maxDuration" ) )
      j.at( "maxDuration" ).get_to( statusEntry.maxDuration );
    if( j.contains( "statusRefreshPolicy" ) )
      j.at( "statusRefreshPolicy" ).get_to( statusEntry.statusRefreshPolicy );
    if( j.contains( "flag" ) )
      j.at( "flag" ).get_to( statusEntry.flag );
    if( j.contains( "modifiers" ) )
      j.at( "modifiers" ).get_to( statusEntry.modifiers );
    if( j.contains( "groundAOE" ) )
      j.at( "groundAOE" ).get_to( statusEntry.groundAOE );
  }

  inline void from_json( const nlohmann::json& j, ActionEntry& action )
  {
    j.at( "potency" ).get_to( action.potency );
    if( j.contains( "enhancement" ) )
    {
      const auto& enhancement = j.at( "enhancement" );
      const auto& status = enhancement.at( "consumeStatus" );
      const auto& potency = enhancement.at( "potency" );
      if( !status.is_number_integer() || status <= 0 || status > UINT16_MAX ||
          !potency.is_number_integer() || potency <= 0 || potency > UINT16_MAX || !action.potency )
        throw std::runtime_error( "An enhanced attack requires a status and both potency values" );
      status.get_to( action.potencyStatus );
      potency.get_to( action.enhancedPotency );
    }
    j.at( "comboPotency" ).get_to( action.comboPotency );
    j.at( "flankPotency" ).get_to( action.flankPotency );
    j.at( "frontPotency" ).get_to( action.frontPotency );
    j.at( "rearPotency" ).get_to( action.rearPotency );
    j.at( "curePotency" ).get_to( action.curePotency );
    j.at( "restorePercentage" ).get_to( action.restoreMPPercentage );
    action.restoreTP = j.value( "restoreTP", 0u );
    action.cleanse = j.value( "cleanse", false );
    action.interruptCast = j.value( "interruptCast", false );
    action.knockback = j.value( "knockback", 0u );
    action.drawIn = j.value( "drawIn", false );
    j.at( "nextCombo" ).get_to( action.nextCombo );
    j.at( "targetFilter" ).get_to( action.targetFilter );
    j.at( "aggroModifier" ).get_to( action.aggroModifier );
    j.at( "statuses" ).at( "caster" ).get_to( action.statuses.caster );
    j.at( "statuses" ).at( "target" ).get_to( action.statuses.target );
  }
}// namespace Sapphire::World::Action
