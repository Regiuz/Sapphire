#pragma once

#include <cstdint>

namespace Sapphire::World::HowlingEye
{
  constexpr uint32_t FirstMonolith = 4246138;
  constexpr uint32_t FirstHardMonolith = 4261604;
  constexpr unsigned Pillars = 4;
  constexpr unsigned Sections = 3;
  constexpr unsigned MonolithHp = 8210;
  constexpr unsigned HardMonolithHp = 27780;

  constexpr unsigned sectionsRemaining( unsigned hp, unsigned maxHp = MonolithHp )
  {
    if( hp >= maxHp )
      return Sections;
    return ( Sections * hp + maxHp - 1 ) / maxHp;
  }

  // m0092b0001. BNpcState rows 26..29 remove the top, middle and base
  // in order. Both Create and live changes must describe the same stack.
  constexpr uint8_t modelState( unsigned hp, unsigned maxHp = MonolithHp )
  {
    return static_cast< uint8_t >( 26 + Sections - sectionsRemaining( hp, maxHp ) );
  }

  // Typical damage to monoliths in archived Normal fights, and Hard values.
  constexpr unsigned pillarDamage( uint32_t actionId )
  {
    switch( actionId )
    {
      case 656: return 991; // Friction
      case 657: return 752; // Downburst
      case 658: return 743; // Wicked Wheel
      case 659: return 755; // Slipstream
      case 665: return 745; // Featherlance
      case 667: return 755; // Mistral Song
      case 1379: return 3348; // Hard Friction
      case 1380: return 2521; // Hard Downburst
      case 1381: return 2511; // Hard Wicked Wheel
      case 1382: return 2521; // Hard Slipstream
      case 1388: return 2504; // Hard Featherlance
      case 1384: // Hard Mistral Shriek from the center
      case 1390: return 2541; // Hard Mistral Song
      default: return 0;
    }
  }

  // Estimated level-44 tuning. Losing the last few stones is much more
  // dangerous. Keep the hit in the ordinary damage and mitigation path.
  constexpr unsigned blastPotency( unsigned remaining )
  {
    const unsigned lost = remaining < Pillars * Sections ? Pillars * Sections - remaining : 0;
    const unsigned protection = remaining + 1;
    return 1000 + 10 * lost + 230 * lost / ( protection * protection );
  }
}
