#pragma once

#include <stdexcept>
#include <string_view>
#include <recastnavigation/Detour/Include/DetourNavMeshQuery.h>
#include <recastnavigation/DetourCrowd/Include/DetourCrowd.h>
#include <recastnavigation/DetourTileCache/Include/DetourTileCache.h>

namespace Sapphire::Common::Navi
{
  // Detour areas are single values. Polygon flags describe independent query capabilities.
  enum class Surface : unsigned char
  {
    Door = AREA_DOOR, Obstacle = AREA_OBSTACLE, SightOnly = 12, MovementOnly = 13,
    ArenaSeal = 14, Hazard = 15, Slow = 16
  };

  inline Surface parseSurface( std::string_view value )
  {
    if( value == "door" ) return Surface::Door;
    if( value == "obstacle" ) return Surface::Obstacle;
    if( value == "sightOnly" ) return Surface::SightOnly;
    if( value == "movementOnly" ) return Surface::MovementOnly;
    if( value == "arenaSeal" ) return Surface::ArenaSeal;
    if( value == "hazard" ) return Surface::Hazard;
    if( value == "slow" ) return Surface::Slow;
    throw std::invalid_argument( "Unknown navigation collision surface" );
  }

  constexpr unsigned short BlockSight = 0x08, ArenaBoundary = 0x10, Hazard = 0x20, Slow = 0x40;
  constexpr unsigned short MovementBlockers = FLAG_DOOR | FLAG_OBSTACLE | ArenaBoundary;

  inline unsigned short polygonFlags( unsigned char area )
  {
    if( area == AREA_GROUND || area == 0 )
      return FLAG_WALK;
    switch( static_cast< Surface >( area ) )
    {
      case Surface::Door: return FLAG_DOOR | BlockSight;
      case Surface::Obstacle: return FLAG_OBSTACLE | BlockSight;
      case Surface::SightOnly: return FLAG_WALK | BlockSight;
      case Surface::MovementOnly: return FLAG_OBSTACLE;
      case Surface::ArenaSeal: return FLAG_DOOR | ArenaBoundary | BlockSight;
      case Surface::Hazard: return FLAG_WALK | Hazard;
      case Surface::Slow: return FLAG_WALK | Slow;
    }
    return 0;
  }

  enum class Query { Walk, IgnoreObstacles, Sight };

  inline dtQueryFilter queryFilter( Query policy = Query::Walk )
  {
    dtQueryFilter result;
    result.setIncludeFlags( policy == Query::Walk ? FLAG_WALK : FLAG_ALL );
    result.setExcludeFlags( policy == Query::Walk ? MovementBlockers : policy == Query::Sight ? BlockSight : 0 );
    if( policy == Query::Walk )
    {
      result.setAreaCost( static_cast< int >( Surface::Hazard ), 8.f );
      result.setAreaCost( static_cast< int >( Surface::Slow ), 1.5f );
    }
    return result;
  }

  enum class CrowdFilterIndex : unsigned char { Default, IgnoreObstacles };

  inline void configureFilters( dtCrowd& crowd )
  {
    *crowd.getEditableFilter( static_cast< int >( CrowdFilterIndex::Default ) ) = queryFilter();
    *crowd.getEditableFilter( static_cast< int >( CrowdFilterIndex::IgnoreObstacles ) ) = queryFilter( Query::IgnoreObstacles );
  }
}
