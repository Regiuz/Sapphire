#pragma once

#include "EventDefs.h"
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <utility>

namespace Sapphire::Event
{
  // Resolve the handler AND the scene. The same script can put a trade window,
  // a directed shot and a normal conversation in three consecutive scenes.
  inline bool usesSceneCamera( uint32_t handler, uint16_t scene )
  {
    using Key = std::pair< uint32_t, uint16_t >;
    static constexpr Key cameras[] = {
#include "CameraScenes.inc"
    };

    switch( handler >> 16 )
    {
      case 0x0001: // Quest
      case 0x000B: // CustomTalk
      case 0x8006: // QuestBattleDirector
        return std::binary_search( std::begin( cameras ), std::end( cameras ), Key{ handler, scene } );
      case 0x0002: // Warp pre/post transport movies
        return scene == 1000 || scene == 1001;
      case 0x0013: // City opening, before the tutorial prompts
        return scene == 0 && handler >= 0x130001 && handler <= 0x130003;
      case 0x8003: // InstanceContentDirector. Scene 1 is also used for setup without a movie.
        return scene == 3 || scene == 4 || scene == 6;
      case 0x8004: // PublicContentDirector
        return scene == 3;
      default:
        return false;
    }
  }

  inline uint32_t sceneFlags( uint32_t handler, uint16_t scene, uint32_t requested )
  {
    // These three 3.3 transitions retain the cinematic mask across a fade
    // or skip even though the next function does not issue a camera command.
    if( ( handler == 67153 && scene == 10 ) || ( handler == 0x80060032 && scene == 7 ) ||
        ( handler == 0x8006006B && scene == 5 ) )
      return requested | SET_BASE | HIDE_HOTBAR;

    if( !usesSceneCamera( handler, scene ) )
      return requested;

    // Apply just presentation and cutscene state. Preserve each script's
    // choices about props, NPCs, audio, combat restrictions and skipping.
    constexpr uint32_t presentation = NO_DEFAULT_CAMERA | FADE_OUT | CONDITION_CUTSCENE | HIDE_UI | HIDE_HOTBAR |
                                      INVIS_OTHER_PC | INVIS_PARTY_PC | INVIS_ALLIANCE_PC |
                                      INVIS_PARTY_BUDDY | INVIS_ALLIANCE_BUDDY | INVIS_COMPANION;
    return requested | presentation;
  }
}
