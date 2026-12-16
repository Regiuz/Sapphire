#include "CompanionNavigation.h"
#include "Action/Action.h"

#include <Logging/Logger.h>
#include <Util/UtilMath.h>

#include <algorithm>
#include <cmath>
#include <utility>

using namespace Sapphire;
using namespace Sapphire::World;

namespace
{
  constexpr float companionRadius = 0.36f;
}

CompanionNavigation::CompanionNavigation( std::shared_ptr< Common::Navi::NaviProvider > pProvider )
    : m_pNaviProvider( std::move( pProvider ) ), m_pCrowd( std::make_unique< dtCrowd >() )
{
  m_ready = m_pNaviProvider && m_pNaviProvider->hasNaviMesh() &&
            m_pNaviProvider->initCrowd( *m_pCrowd, static_cast< int >( m_agents.size() ), companionRadius ) &&
            dtStatusSucceed( m_query.init( m_pNaviProvider->getNavMesh(), 2048 ) );
  if( m_ready )
  {
    const auto& name = m_pNaviProvider->getInternalName();
    const auto path = std::filesystem::path( m_pNaviProvider->getNaviPath() ) / name / ( name + ".ground" );
    if( !m_ground.load( path ) )
      Logger::warn( "No ground collision for {}, using Detour heights", name );
  }
}

CompanionNavigation::Position CompanionNavigation::getPosition( int id ) const
{
  const auto* pos = m_pCrowd->getAgent( id )->npos;
  return { pos[ 0 ], pos[ 1 ], pos[ 2 ] };
}

float CompanionNavigation::getSpeed( size_t slot ) const
{
  const auto* pAgent = m_pCrowd->getAgent( m_agents[ slot ].id );
  return pAgent ? std::hypot( pAgent->vel[ 0 ], pAgent->vel[ 2 ] ) : 0.f;
}

bool CompanionNavigation::blocked( const Position& from, const Position& to ) const
{
  const float dx = to.x - from.x;
  const float dz = to.z - from.z;
  const float lengthSq = dx * dx + dz * dz;
  for( const auto& obstacle : m_obstacles )
  {
    // Test the whole step against the occupied disc on this floor.
    const float x = obstacle.center.x - from.x;
    const float z = obstacle.center.z - from.z;
    const float along = x * dx + z * dz;
    // If a moving monster has covered us, allow movement back out.
    if( lengthSq > 0.f && along <= 0.f )
      continue;
    const float t = lengthSq > 0.f ? std::min( along / lengthSq, 1.f ) : 0.f;
    const float gapX = x - t * dx;
    const float gapZ = z - t * dz;
    const float clearance = obstacle.radius + companionRadius + 0.15f;
    if( gapX * gapX + gapZ * gapZ < clearance * clearance &&
        std::abs( obstacle.center.y - ( from.y + t * ( to.y - from.y ) ) ) < 3.f )
      return true;
  }
  return false;
}

void CompanionNavigation::advance( float seconds )
{
  std::array< Position, Common::OfflineRoster::suggestions.size() > previous{};
  for( size_t i = 0; i < m_agents.size(); ++i )
  {
    if( m_agents[ i ].id >= 0 )
      previous[ i ] = getPosition( m_agents[ i ].id );
  }
  m_pCrowd->update( seconds, nullptr );
  for( size_t i = 0; i < m_agents.size(); ++i )
  {
    const auto& agent = m_agents[ i ];
    if( agent.id < 0 )
      continue;
    const auto& from = previous[ i ];
    const auto to = getPosition( agent.id );
    const auto obstructed = [&]( const Position& point ) {
      return blocked( from, point ) || ( !m_hazards.empty() && !unsafe( from ) && unsafe( point ) );
    };
    if( ( from.x == to.x && from.z == to.z ) || !obstructed( to ) )
      continue;

    // Try short turns to either side. Move the corridor as well as the actor so
    // the next steering step starts on the same walkable floor.
    auto* pAgent = m_pCrowd->getEditableAgent( agent.id );
    const float dx = to.x - from.x;
    const float dz = to.z - from.z;
    const float stride = std::hypot( dx, dz );
    const float heading = std::atan2( dx, dz );
    for( int turn : { 1, -1, 2, -2, 3, -3, 4, -4 } )
    {
      const float angle = heading + turn * 0.52359878f;
      Position candidate{ from.x + stride * std::sin( angle ), from.y, from.z + stride * std::cos( angle ) };
      if( obstructed( candidate ) || !hasLineOfSight( from, candidate ) )
        continue;
      const float desired[]{ candidate.x, candidate.y, candidate.z };
      if( pAgent->corridor.movePosition( desired, &m_query, &m_filter ) )
      {
        std::copy_n( pAgent->corridor.getPos(), 3, pAgent->npos );
        if( !obstructed( getPosition( agent.id ) ) )
          break;
      }
    }
    if( obstructed( getPosition( agent.id ) ) )
    {
      const float origin[]{ from.x, from.y, from.z };
      pAgent->corridor.movePosition( origin, &m_query, &m_filter );
      std::copy_n( pAgent->corridor.getPos(), 3, pAgent->npos );
    }
    pAgent->vel[ 0 ] = ( pAgent->npos[ 0 ] - from.x ) / seconds;
    pAgent->vel[ 2 ] = ( pAgent->npos[ 2 ] - from.z ) / seconds;
  }
}

bool CompanionNavigation::unsafe( const Position& position ) const
{
  for( const auto& hazard : m_hazards )
  {
    auto pAction = hazard.lock();
    if( pAction && pAction->coversPosition( position ) )
      return true;
  }
  return false;
}

bool CompanionNavigation::planEscape( size_t slot, const Position& position )
{
  auto& agent = m_agents[ slot ];
  const auto clear = [&]( const Position& floor ) {
    return !unsafe( floor ) && !unsafe( { floor.x + 0.45f, floor.y, floor.z } ) &&
           !unsafe( { floor.x - 0.45f, floor.y, floor.z } ) && !unsafe( { floor.x, floor.y, floor.z + 0.45f } ) &&
           !unsafe( { floor.x, floor.y, floor.z - 0.45f } );
  };

  if( agent.evading )
  {
    if( !m_hazards.empty() && !clear( position ) && clear( agent.escape ) &&
        !blocked( position, agent.escape ) && hasLineOfSight( position, agent.escape ) )
      return true;
    agent.evading = false;
    stop( slot );
  }

  if( agent.id < 0 || !unsafe( position ) )
    return false;

  // Only interrupt a cast if there is actually somewhere to go. A raid-wide
  // attack must not cause everyone to abandon their casts and run away.
  float best = 100.f;
  for( int ring = 1; ring <= 14 && ring < best + 1.f; ++ring )
  {
    for( int j = 0; j < 20; ++j )
    {
      const auto angle = j * 0.31415927f + slot * 0.67f;
      Position candidate{ position.x + std::sin( angle ) * ring, position.y, position.z + std::cos( angle ) * ring };
      Position floor{};
      if( unsafe( candidate ) || !project( candidate, floor ) || !clear( floor ) ||
          blocked( position, floor ) || !hasLineOfSight( position, floor ) )
        continue;
      float height = 0.f;
      if( !m_ground.empty() && !m_ground.getHeight( floor.x, floor.y, floor.z, height ) )
        continue;
      float score = Common::Util::distance( position, floor );
      for( const auto& other : m_agents )
      {
        if( &other != &agent && other.id >= 0 )
        {
          const auto occupied = other.evading ? other.escape : getPosition( other.id );
          score += std::max( 0.f, 1.4f - Common::Util::distance( occupied, floor ) ) * 2.f;
        }
      }
      if( score < best )
      {
        best = score;
        agent.escape = floor;
        agent.evading = true;
        agent.nextPlan = 0;
      }
    }
  }
  return agent.evading;
}

void CompanionNavigation::update( uint64_t tickCount, std::vector< Obstacle > obstacles,
                                  std::vector< std::weak_ptr< Action::Action > > hazards )
{
  m_hazards = std::move( hazards );
  m_obstacles = std::move( obstacles );
  // Brake before the next crowd step if a new telegraph cuts across a path.
  for( size_t i = 0; i < m_agents.size() && !m_hazards.empty(); ++i )
  {
    const auto& agent = m_agents[ i ];
    if( agent.id >= 0 && agent.moving && !agent.evading && unsafe( agent.goal ) && !unsafe( getPosition( agent.id ) ) )
      stop( i );
  }
  if( m_ready && m_lastUpdate && tickCount > m_lastUpdate )
  {
    // Bound catch-up after loading and integrate in at most 50 ms steps.
    const auto elapsed = std::min< uint64_t >( tickCount - m_lastUpdate, 250 );
    const auto steps = ( elapsed + 49 ) / 50;
    for( uint64_t i = 0; i < steps; ++i )
      advance( static_cast< float >( elapsed ) / ( 1000.f * steps ) );
  }
  m_lastUpdate = tickCount;
}

void CompanionNavigation::stop( size_t slot )
{
  auto& agent = m_agents[ slot ];
  if( agent.id >= 0 && agent.moving )
    m_pCrowd->resetMoveTarget( agent.id );
  agent.moving = false;
  agent.nextPlan = 0;
}

void CompanionNavigation::remove( size_t slot )
{
  auto& agent = m_agents[ slot ];
  if( agent.id >= 0 )
    m_pCrowd->removeAgent( agent.id );
  agent = {};
}

dtPolyRef CompanionNavigation::project( const Position& point, Position& result ) const
{
  if( !m_ready )
    return 0;
  const float coordinates[]{ point.x, point.y, point.z };
  float nearest[ 3 ];
  // Keep the search local, especially on bridges, ramps and stacked floors.
  float extents[]{ 0.85f, 1.8f, 0.85f };
  dtPolyRef ref = 0;
  if( dtStatusFailed( m_query.findNearestPoly( coordinates, extents, &m_filter, &ref, nearest ) ) || !ref )
    return 0;
  result = { nearest[ 0 ], nearest[ 1 ], nearest[ 2 ] };
  if( std::abs( result.y - point.y ) > 1.8f || std::hypot( result.x - point.x, result.z - point.z ) > 0.85f )
    return 0;
  return ref;
}

bool CompanionNavigation::followGround( Agent& agent, const Position& surface, Position& position ) const
{
  position = surface;
  if( m_ground.empty() )
    return true;

  // The simplified Detour surface can rise well above a continuous slope.
  // Prefer the floor under the route so we stay on top of raised walkways.
  // When the surface diverges, continue from the last floor across short steps.
  const auto& last = agent.lastPosition;
  const float travel = std::hypot( surface.x - last.x, surface.z - last.z );
  const bool nearby = agent.hasPosition && travel < 1.5f;
  float height = 0.f;
  bool supported = m_ground.getHeight( surface.x, surface.y, surface.z, height );
  if( !supported && nearby )
    supported = m_ground.getHeight( surface.x, last.y, surface.z, height ) && std::abs( height - surface.y ) < 2.f;

  if( supported )
    position.y = height;
  else if( nearby )
  {
    // Cross gaps in the collision data without snapping up to the navmesh.
    const float rise = travel * 1.5f;
    position.y = std::clamp( surface.y, last.y - rise, last.y + rise );
  }
  agent.lastPosition = position;
  agent.hasPosition = true;
  return supported;
}

bool CompanionNavigation::hasLineOfSight( const Position& start, const Position& end ) const
{
  Position a{}, b{};
  auto ref = project( start, a );
  if( !ref || !project( end, b ) )
    return false;
  float from[]{ a.x, a.y, a.z }, to[]{ b.x, b.y, b.z };
  dtPolyRef path[ 128 ];
  dtRaycastHit hit{};
  hit.path = path;
  hit.maxPath = 128;
  if( dtStatusFailed( m_query.raycast( ref, from, to, &m_filter, 0, &hit ) ) || hit.t < 1.f || !hit.pathCount )
    return false;
  // A Detour ray is 2D. Verify that it ended on the intended floor as well.
  float height = 0;
  return dtStatusSucceed( m_query.getPolyHeight( path[ hit.pathCount - 1 ], to, &height ) ) &&
         std::abs( height - b.y ) < 0.8f;
}

bool CompanionNavigation::chooseGoal( size_t slot, const Position& anchor, const Position& from, const Position& owner,
                                      float targetDistance, Position& result ) const
{
  Position center{};
  if( !project( anchor, center ) )
    return false;
  // Prefer nearby floor on the approach side. Reserve space at other agents'
  // destinations so the crowd doesn't try to funnel everyone onto a single point.
  float best = 1.e9f;
  const bool combat = targetDistance > 0.f;
  const float targetRadius = combat ? m_agents[ slot ].targetRadius : 0.f;
  const float approach = combat ? std::atan2( owner.x - center.x, owner.z - center.z ) : 0.f;
  // Try the preferred radius first. In tight quarters work inward to a visible, supported floor.
  const int rings = targetDistance > 4.f ? 4 : 1;
  for( int j = 0; j < 18 * rings; ++j )
  {
    if( j && j % 18 == 0 && best < 1.e9f )
      break;
    const float angle = approach + ( j % 18 ) * ( combat && m_agents[ slot ].tanking ? 0.34906585f : 2.39996323f );
    const int ring = j % 3;
    float radius = 1.7f + ring * 0.85f;
    if( combat )
      radius = targetRadius + ( j >= 54 ? 2.f : targetDistance * ( 1.f - ( j / 18 ) * 0.33f ) );
    else if( m_agents[ slot ].spacing == 1 )
      radius = 1.25f + ring * 0.5f;
    else if( m_agents[ slot ].spacing == 2 )
      radius = 3.2f + ring * 0.95f;

    Position candidate{ center.x + std::sin( angle ) * radius, center.y, center.z + std::cos( angle ) * radius };
    Position floor{};
    if( !project( candidate, floor ) || Common::Util::distance( center, floor ) < targetRadius + 1.15f ||
        blocked( floor, floor ) || unsafe( floor ) )
      continue;
    if( combat && ( Common::Util::distance( center, floor ) > radius + 0.35f ||
                    Common::Util::distance( owner, floor ) > 29.f ) )
      continue;
    float score = Common::Util::distance( from, floor );
    if( combat && m_agents[ slot ].tanking )
    {
      // Work around the hitbox in visible steps, facing the enemy away
      // from the leader through normal enmity and BNpc facing updates.
      if( blocked( from, floor ) || !hasLineOfSight( from, floor ) )
        continue;
      const auto angleToFloor = std::atan2( floor.x - center.x, floor.z - center.z );
      score = score * 0.15f + ( 1.f + std::cos( angleToFloor - approach ) ) * radius * 2.f;
    }
    else
    {
      if( blocked( from, floor ) )
        score += 12.f;
      if( combat )
        score += Common::Util::distance( owner, floor ) * 0.35f;
    }
    for( size_t k = 0; k < m_agents.size(); ++k )
    {
      if( slot == k || m_agents[ k ].id < 0 )
        continue;
      auto& other = m_agents[ k ];
      auto occupied = other.moving ? other.goal : getPosition( other.id );
      score += std::max( 0.f, 1.65f - Common::Util::distance( occupied, floor ) ) * 6.f;
    }
    if( score >= best || !hasLineOfSight( center, floor ) || ( combat && !hasLineOfSight( floor, center ) ) )
      continue;
    // Avoid parking on the simplified edge of a polygon above a gap.
    float height = 0.f;
    if( !m_ground.empty() && !m_ground.getHeight( floor.x, floor.y, floor.z, height ) )
      continue;
    best = score;
    result = floor;
  }
  if( best < 1.e9f )
    return true;
  // Only fall back to the leader's position if the floor there is free.
  if( combat || blocked( center, center ) || unsafe( center ) )
    return false;
  result = center;
  float height = 0.f;
  return m_ground.empty() || m_ground.getHeight( center.x, center.y, center.z, height );
}

bool CompanionNavigation::smokeTest( std::shared_ptr< Common::Navi::NaviProvider > pProvider, Position& start )
{
  CompanionNavigation crowd( pProvider );
  if( !crowd.m_ready )
    return false;
  if( pProvider->getInternalName() == "f1f1" )
  {
    // Central Shroud, near layout 1408325. The route crosses the edge of
    // the initial floor search while the actual ground rises gradually.
    const Position slope[]{
            { 106.555f, 16.1973f, -262.986f },
            { 106.909f, 16.5216f, -263.555f },
            { 107.322f, 16.6717f, -264.076f },
            { 107.741f, 16.7055f, -264.592f },
            { 108.164f, 16.7390f, -265.105f },
            { 108.587f, 16.7726f, -265.620f },
            { 109.013f, 16.8059f, -266.131f },
    };
    Agent agent{};
    Position floor{};
    for( const auto& surface : slope )
    {
      const auto previous = floor;
      const bool first = !agent.hasPosition;
      if( !crowd.followGround( agent, surface, floor ) || floor.x != surface.x || floor.z != surface.z ||
          ( !first && std::abs( floor.y - previous.y ) > 0.25f ) )
        return false;
    }
    Logger::info( "Central Shroud slope traversal passed" );
  }
  // Pick two nearby points connected by a detour, with a blocked direct route.
  const bool oldGridania = pProvider->getInternalName() == "f1t2";
  const float center[]{ oldGridania ? -115.f : 0.f, 0.f, oldGridania ? -137.f : 0.f };
  const float extent[]{ 60, 80, 60 };
  float a[ 3 ]{};
  float b[ 3 ]{};
  dtPolyRef first = 0;
  dtPolyRef last = 0;
  dtPolyRef path[ 128 ];
  if( dtStatusFailed( crowd.m_query.findNearestPoly( center, extent, &crowd.m_filter, &first, a ) ) || !first )
    return false;
  start = { a[ 0 ], a[ 1 ], a[ 2 ] };
  Position end{};
  bool found = false;
  for( int j = 0; j < 120 && !found; ++j )
  {
    const float angle = j * 2.39996323f;
    float radius = 14.f + static_cast< float >( j % 15 );
    const float candidate[]{ a[ 0 ] + radius * std::sin( angle ), a[ 1 ], a[ 2 ] + radius * std::cos( angle ) };
    float box[]{ 1.f, 6.f, 1.f };
    if( dtStatusFailed( crowd.m_query.findNearestPoly( candidate, box, &crowd.m_filter, &last, b ) ) || !last )
      continue;
    end = { b[ 0 ], b[ 1 ], b[ 2 ] };
    if( crowd.hasLineOfSight( start, end ) )
      continue;
    int count = 0;
    found = dtStatusSucceed( crowd.m_query.findPath( first, last, a, b, &crowd.m_filter, path, &count, 128 ) ) &&
            count > 1 && path[ count - 1 ] == last;
  }
  if( !found )
  {
    Logger::error( "No test detour on mesh" );
    return false;
  }
  Logger::info( "Testing detour from ({},{},{}) to ({},{},{})", a[ 0 ], a[ 1 ], a[ 2 ], b[ 0 ], b[ 1 ], b[ 2 ] );
  std::array< Position, Common::OfflineRoster::suggestions.size() > positions{};
  for( size_t i = 0; i < positions.size(); ++i )
  {
    if( !crowd.step( i, 0, start, start, 0.f, positions[ i ] ) )
      return false;
  }

  size_t grounded = 0;
  float maxCorrection = 0.f;
  for( int tick = 1; tick <= 300; ++tick )
  {
    crowd.advance( 0.05f );
    for( size_t i = 0; i < positions.size(); ++i )
    {
      auto prev = positions[ i ];
      Position projected{};
      if( !crowd.step( i, tick * 50, end, end, 0.f, positions[ i ] ) ||
          Common::Util::distance( positions[ i ], prev ) > 1.f || !crowd.project( positions[ i ], projected ) )
        return false;
      const auto& pos = positions[ i ];
      float height = projected.y;
      if( crowd.m_ground.getHeight( projected.x, projected.y, projected.z, height ) )
      {
        ++grounded;
        maxCorrection = std::max( maxCorrection, std::abs( height - projected.y ) );
      }
      if( std::abs( pos.y - height ) > 0.01f )
        return false;
    }
  }
  for( size_t i = 0; i < positions.size(); ++i )
  {
    if( Common::Util::distance( positions[ i ], end ) > 5.f || !crowd.hasLineOfSight( positions[ i ], end ) )
    {
      Logger::error( "Companion {} stopped {} from navigation test goal", i + 1,
                     Common::Util::distance( positions[ i ], end ) );
      return false;
    }
    for( size_t j = 0; j < i; ++j )
    {
      if( Common::Util::distance( positions[ i ], positions[ j ] ) < 0.6f )
        return false;
    }

    int id = crowd.m_agents[ i ].id;
    crowd.remove( i );
    if( crowd.m_pCrowd->getAgent( id )->active )
      return false;
  }
  Logger::info( "Seven companions navigated around a blocked line of sight and regrouped. "
                "{} collision samples, maximum height correction {}.",
                grounded, maxCorrection );
  if( grounded != positions.size() * 300 )
    return false;
  if( pProvider->getInternalName() == "f1f1" )
  {
    // Find open terrain on the installed mesh and exercise both backing off and closing in.
    Position centerPoint{};
    Position approach{};
    bool open = false;
    for( int i = 0; i < 128 && !open; ++i )
    {
      float sample[]{ start.x + ( i % 16 - 8 ) * 10.f, start.y, start.z + ( i / 16 - 4 ) * 10.f };
      if( dtStatusFailed( crowd.m_query.findNearestPoly( sample, extent, &crowd.m_filter, &first, a ) ) || !first )
        continue;
      centerPoint = { a[ 0 ], a[ 1 ], a[ 2 ] };
      Position goal{};
      open = crowd.chooseGoal( 0, centerPoint, centerPoint, centerPoint, 26.5f, goal ) &&
             Common::Util::distance( goal, centerPoint ) > 25.f &&
             crowd.chooseGoal( 0, centerPoint, centerPoint, centerPoint, 14.f, approach ) &&
             Common::Util::distance( approach, centerPoint ) > 13.f;
    }
    if( !open )
      return false;
    uint64_t time = 0;
    Common::OfflineRoster::Member archer{ 5, 1, true, "Range Test" };
    for( auto range : { Common::OfflineRoster::Mid, Common::OfflineRoster::Max, Common::OfflineRoster::Close } )
    {
      archer.targetRange = range;
      const auto requested = Common::OfflineRoster::targetDistance( archer );
      for( int tick = 0; tick < 240; ++tick )
      {
        crowd.advance( 0.05f );
        time += 50;
        if( !crowd.step( 0, time, centerPoint, centerPoint, requested, positions[ 0 ] ) )
          return false;
      }
      const float actual = Common::Util::distance( positions[ 0 ], centerPoint );
      Logger::info( "Companion target distance requested {}, reached {} at ({}, {}, {}) from ({}, {}, {})",
                    requested, actual, positions[ 0 ].x, positions[ 0 ].y, positions[ 0 ].z,
                    centerPoint.x, centerPoint.y, centerPoint.z );
      if( std::abs( actual - requested ) > 1.5f || !crowd.hasLineOfSight( positions[ 0 ], centerPoint ) )
        return false;
    }
    crowd.remove( 0 );

    // Put a second monster across the direct approach to a large melee target.
    // Both are real agents in the territory crowd, independent of the party.
    Position middle{};
    if( !crowd.project( { ( centerPoint.x + approach.x ) * 0.5f, ( centerPoint.y + approach.y ) * 0.5f,
                          ( centerPoint.z + approach.z ) * 0.5f },
                        middle ) )
      return false;
    constexpr float bossRadius = 4.f;
    constexpr float otherRadius = 1.f;
    const auto boss = pProvider->addAgent( centerPoint, bossRadius, 7.5f );
    const auto other = pProvider->addAgent( middle, otherRadius, 7.5f );
    if( boss < 0 || other < 0 )
      return false;
    const auto bossPos = pProvider->getAgentPos( boss );
    const auto otherPos = pProvider->getAgentPos( other );
    bool clear = true;
    for( int tick = 0; tick < 160 && clear; ++tick )
    {
      time += 100;
      pProvider->update( 0.1f );
      crowd.update( time, { { bossPos, bossRadius }, { otherPos, otherRadius } } );
      for( size_t i = 0; i < positions.size(); ++i )
      {
        auto& pos = positions[ i ];
        if( !crowd.step( i, time, approach, bossPos, 1.8f, pos, 0, bossRadius ) ||
            std::hypot( pos.x - bossPos.x, pos.z - bossPos.z ) < bossRadius + companionRadius ||
            std::hypot( pos.x - otherPos.x, pos.z - otherPos.z ) < otherRadius + companionRadius )
        {
          Logger::error( "Companion {} entered an occupied hitbox on tick {}", i + 1, tick );
          clear = false;
          break;
        }
      }
      if( Common::Util::distance( bossPos, pProvider->getAgentPos( boss ) ) > 0.01f ||
          Common::Util::distance( otherPos, pProvider->getAgentPos( other ) ) > 0.01f )
      {
        Logger::error( "A companion displaced a territory agent" );
        clear = false;
      }
    }
    pProvider->removeAgent( boss );
    pProvider->removeAgent( other );
    if( !clear )
      return false;
    for( const auto& pos : positions )
    {
      const auto gap = Common::Util::distance( pos, bossPos ) - bossRadius;
      if( gap > 4.f || !crowd.hasLineOfSight( pos, bossPos ) )
      {
        Logger::error( "Companion stopped {} from the target hitbox", gap );
        return false;
      }
    }
    Logger::info( "Seven companions reached melee range without overlapping or moving either monster" );

    // Introduce a blocker after the companion has already committed to a clear path.
    for( size_t i = 0; i < positions.size(); ++i )
      crowd.remove( i );
    crowd.update( time += 100, { { bossPos, bossRadius } } );
    Position pos{};
    if( !crowd.step( 0, time, approach, bossPos, 1.8f, pos, 0, bossRadius ) || !crowd.m_agents[ 0 ].moving )
      return false;
    const auto goal = crowd.m_agents[ 0 ].goal;
    const Position blocker{ ( pos.x + goal.x ) * 0.5f, ( pos.y + goal.y ) * 0.5f, ( pos.z + goal.z ) * 0.5f };
    for( int tick = 0; tick < 160; ++tick )
    {
      time += 100;
      crowd.update( time, { { bossPos, bossRadius }, { blocker, otherRadius } } );
      if( !crowd.step( 0, time, approach, bossPos, 1.8f, pos, 0, bossRadius ) ||
          std::hypot( pos.x - blocker.x, pos.z - blocker.z ) < otherRadius + companionRadius )
        return false;
    }
    if( Common::Util::distance( pos, bossPos ) > bossRadius + 4.f )
      return false;
    Logger::info( "Companion avoided a monster entering its planned route" );

    // The first boss can be backed against a cliff. Find a second site
    // with an unobstructed melee ring to test circling the target.
    crowd.remove( 0 );
    Position arena{};
    Position leader{};
    bool found = false;
    for( int i = 0; i < 256 && !found; ++i )
    {
      float sample[]{ start.x + ( i % 16 - 8 ) * 10.f, start.y, start.z + ( i / 16 - 8 ) * 10.f };
      if( dtStatusFailed( crowd.m_query.findNearestPoly( sample, extent, &crowd.m_filter, &first, a ) ) || !first )
        continue;
      arena = { a[ 0 ], a[ 1 ], a[ 2 ] };
      found = crowd.project( { arena.x, arena.y, arena.z + 10.f }, leader ) && crowd.hasLineOfSight( arena, leader );
      for( int step = 0; step < 18 && found; ++step )
      {
        const auto angle = step * 0.34906585f;
        Position candidate{ arena.x + 5.8f * std::sin( angle ), arena.y, arena.z + 5.8f * std::cos( angle ) };
        Position floor{};
        found = crowd.project( candidate, floor ) && crowd.hasLineOfSight( arena, floor ) &&
                crowd.hasLineOfSight( floor, arena );
      }
    }
    if( !found )
    {
      Logger::error( "No open area for tank positioning test" );
      return false;
    }
    for( int tick = 0; tick < 140; ++tick )
    {
      time += 100;
      crowd.update( time, { { arena, bossRadius } } );
      if( !crowd.step( 0, time, leader, arena, 1.8f, pos, 0, bossRadius, true ) ||
          Common::Util::distance( pos, arena ) < bossRadius + companionRadius )
        return false;
    }
    if( pos.z > arena.z - bossRadius || Common::Util::distance( pos, arena ) > bossRadius + 4.f )
    {
      Logger::error( "Tank failed to round the large target, offset {}, gap {}", pos.z - arena.z,
                     Common::Util::distance( pos, arena ) - bossRadius );
      return false;
    }
    Logger::info( "Tank rounded the hitbox and held the enemy facing away from the party" );
  }
  return true;
}

bool CompanionNavigation::step( size_t slot, uint64_t tickCount, const Position& owner, const Position& focus,
                                float targetDistance, Position& position, int spacing, float targetRadius, bool tanking )
{
  auto& agent = m_agents[ slot ];
  agent.spacing = spacing;
  if( agent.id < 0 )
  {
    Position start{};
    if( !chooseGoal( slot, owner, owner, owner, 0.f, start ) )
      return false;
    dtCrowdAgentParams params{};
    params.height = 3.f;
    params.radius = companionRadius;
    params.maxAcceleration = 40.f;
    params.maxSpeed = agent.pace;
    params.collisionQueryRange = agent.pace * 0.5f;
    params.pathOptimizationRange = agent.pace * 3.f;
    params.updateFlags = DT_CROWD_ANTICIPATE_TURNS | DT_CROWD_OPTIMIZE_VIS | DT_CROWD_OPTIMIZE_TOPO |
                         DT_CROWD_OBSTACLE_AVOIDANCE | DT_CROWD_SEPARATION;
    params.separationWeight = 2.f;
    params.obstacleAvoidanceType = 3;
    const float point[]{ start.x, start.y, start.z };
    agent.id = m_pCrowd->addAgent( point, &params );
    if( agent.id < 0 )
      return false;
    if( Common::Util::distance( start, getPosition( agent.id ) ) > 0.5f )
    {
      remove( slot );
      return false;
    }
  }
  auto* pAgent = m_pCrowd->getEditableAgent( agent.id );
  if( !pAgent->active || pAgent->state == DT_CROWDAGENT_STATE_INVALID )
  {
    remove( slot );
    return false;
  }
  // Read the same corridor position as BNpc::moveTo. A second nearest-poly
  // search can select a different floor at a seam or underneath a bridge.
  const auto surface = getPosition( agent.id );
  const bool supported = followGround( agent, surface, position );
  tanking = tanking && Common::Util::distance( owner, focus ) > 1.f;
  const bool rangeChanged = agent.targetDistance != targetDistance || agent.targetRadius != targetRadius ||
                            agent.tanking != tanking;
  agent.tanking = tanking;
  if( agent.evading )
  {
    if( !agent.moving || Common::Util::distance( agent.goal, agent.escape ) > 0.1f )
    {
      Position floor{};
      const auto ref = project( agent.escape, floor );
      const float point[]{ floor.x, floor.y, floor.z };
      pAgent->params.maxSpeed = agent.pace = 7.5f;
      agent.goal = agent.escape;
      agent.moving = ref && m_pCrowd->requestMoveTarget( agent.id, ref, point );
      agent.evading = agent.moving;
    }
    return true;
  }
  agent.targetDistance = targetDistance;
  agent.targetRadius = targetRadius;
  if( !rangeChanged && tickCount < agent.nextPlan )
    return true;
  // Stagger decisions and slow down on approach. Detour remains in charge of
  // acceleration and the path, including during catch-up.
  agent.nextPlan = tickCount + 210 + ( slot * 73 ) % 170;
  const float distance = Common::Util::distance( surface, focus ) - targetRadius;
  const bool combat = targetDistance > 0.f;
  const float tolerance = targetDistance > 4.f ? 1.25f : 0.4f;
  const float minimum = combat ? targetDistance - tolerance : 1.15f;
  float stop = 3.8f;
  if( combat )
    stop = targetDistance + tolerance;
  else if( spacing == 1 )
    stop = 2.8f;
  else if( spacing == 2 )
    stop = 5.9f;

  float pace = 2.8f;
  const float travel = combat ? std::abs( distance - targetDistance ) : distance;
  if( travel > 12.f )
    pace = 9.f;
  else if( travel > ( combat ? 3.f : stop + 2.f ) )
    pace = 6.7f + static_cast< float >( slot % 4 ) * 0.17f;
  else if( travel > ( combat ? tolerance : stop ) )
    pace = 4.8f;

  if( pace != agent.pace )
  {
    pAgent->params.maxSpeed = pace;
    pAgent->params.collisionQueryRange = pace * 0.5f;
    pAgent->params.pathOptimizationRange = pace * 3.f;
    agent.pace = pace;
  }
  if( !agent.moving || Common::Util::distance( surface, agent.progressPoint ) > 0.45f )
  {
    agent.lastProgress = tickCount;
    agent.progressPoint = surface;
  }
  const bool stalled = tickCount - agent.lastProgress >= 1500;
  // Don't park in a doorway as soon as the leader comes into view. Finish
  // walking to the reserved spot so the agents behind can clear the turn.
  const bool facingAway = !tanking || ( surface.x - focus.x ) * ( owner.x - focus.x ) +
                                        ( surface.z - focus.z ) * ( owner.z - focus.z ) <
                                          -0.85f * ( distance + targetRadius ) * Common::Util::distance( owner, focus );
  const bool settled = facingAway && supported && distance >= minimum && distance < stop && !blocked( surface, surface ) &&
                       ( !combat || Common::Util::distance( surface, owner ) <= 29.f ) &&
                       ( !agent.moving || Common::Util::distance( surface, agent.goal ) < 0.65f ) &&
                       hasLineOfSight( surface, focus );
  if( agent.moving && !rangeChanged && !settled && !stalled && Common::Util::distance( focus, agent.anchor ) <= 0.8f &&
      ( !tanking || Common::Util::distance( surface, agent.goal ) > 0.6f ) &&
      pAgent->targetState != DT_CROWDAGENT_TARGET_NONE && !blocked( agent.goal, agent.goal ) &&
      !unsafe( agent.goal ) && hasLineOfSight( agent.goal, focus ) )
    return true;
  Position target{};
  if( settled || ( !m_hazards.empty() && !unsafe( surface ) && unsafe( focus ) && !combat ) ||
      !chooseGoal( slot, focus, surface, owner, targetDistance, target ) ||
      ( combat && Common::Util::distance( surface, target ) < 0.45f ) )
  {
    if( agent.moving )
      m_pCrowd->resetMoveTarget( agent.id );
    agent.moving = false;
  }
  else
  {
    if( stalled )
      agent.lastProgress = tickCount;
    Position floor{};
    const auto ref = project( target, floor );
    const float point[]{ floor.x, floor.y, floor.z };
    if( !ref || !m_pCrowd->requestMoveTarget( agent.id, ref, point ) )
    {
      this->stop( slot );
      return true;
    }
    agent.goal = target;
    agent.anchor = focus;
    agent.moving = true;
  }
  return true;
}
