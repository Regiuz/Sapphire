#pragma once

#include <cstdint>

namespace Sapphire::World::Action
{
  // Result to first ActionIntegrity, in ms. Rounded medians from
  // docs/capture-audit/npc-timing.csv with at least 30 distinct pairs.
  constexpr uint32_t integrityDelayMs( bool battleNpc, uint32_t action )
  {
    if( !battleNpc )
      return 300;
    switch( action )
    {
      case 9: return 724;
      case 11: return 552;
      case 14: return 1098;
      case 21: return 1649;
      case 75: return 910;
      case 119: return 1210;
      case 120: return 1068;
      case 127: return 1208;
      case 129: return 717;
      case 321: return 919;
      case 387: return 919;
      case 633: return 844;
      case 637: return 847;
      case 866: return 1585;
      case 870: return 590;
      case 871: return 570;
      case 872: return 563;
      case 873: return 753;
      case 966: return 1010;
      case 967: return 839;
      case 968: return 976;
      case 969: return 1200;
      case 970: return 1206;
      case 971: return 977;
      case 1461: return 845;
      case 1874: return 1117;
      case 1920: return 553;
      case 4368: return 913;
      case 4801: return 915;
      case 5000: return 1025;
      default: return 300;
    }
  }
}
