#include "ActorFilter.h"
#include "Actor/Chara.h"
#include "Actor/GameObject.h"
#include "Util/Util.h"
#include "Util/UtilMath.h"
#include <cmath>


Sapphire::World::Util::ActorFilterInRange::ActorFilterInRange( Common::Vector3 aoePos,
                                                               float radius, float innerRadius ) :
  m_aoePos( aoePos ),
  m_radius( radius ),
  m_innerRadius( innerRadius )
{
}

bool Sapphire::World::Util::ActorFilterInRange::conditionApplies( Entity::GameObject& actor )
{
  if( actor.isPlayer() )
    return contains( actor.getPos() );

  const auto hitbox = actor.getAsChara()->getRadius();
  const auto distance = Common::Util::distance( m_aoePos, actor.getPos() );
  return distance <= m_radius + hitbox && distance + hitbox >= m_innerRadius;
}

bool Sapphire::World::Util::ActorFilterInRange::contains( const Common::Vector3& pos ) const
{
  const auto distance = Common::Util::distance( m_aoePos, pos );
  return distance >= m_innerRadius && distance <= m_radius;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////

Sapphire::World::Util::ActorFilterSingleTarget::ActorFilterSingleTarget( uint32_t actorId ) :
  m_actorId( actorId )
{
}

bool Sapphire::World::Util::ActorFilterSingleTarget::conditionApplies( Entity::GameObject& actor )
{
  return actor.getId() == m_actorId;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////

Sapphire::World::Util::ActorFilterBox::ActorFilterBox( Common::Vector3 origin, Common::Vector3 direction,
                                                       float width, float length ) :
  m_aoePos( origin ),
  m_direction( direction ),
  m_width( width ),
  m_length( length )
{
}

bool Sapphire::World::Util::ActorFilterBox::conditionApplies( Entity::GameObject& actor )
{
  return contains( actor.getPos() );
}

bool Sapphire::World::Util::ActorFilterBox::contains( const Common::Vector3& pos ) const
{
  const auto dx = pos.x - m_aoePos.x;
  const auto dz = pos.z - m_aoePos.z;
  const auto forward = dx * m_direction.x + dz * m_direction.z;
  const auto sideways = dx * m_direction.z - dz * m_direction.x;
  return forward >= 0.f && forward <= m_length && std::abs( sideways ) <= m_width * 0.5f;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////

Sapphire::World::Util::ActorFilterCone::ActorFilterCone( Common::Vector3 startPos, Common::Vector3 skillTargetPos, float startAngle, float endAngle ) :
                                                         m_startPos( startPos ), m_skillTargetPos( skillTargetPos ), m_startAngle( startAngle ), m_endAngle( endAngle )
{
}

bool Sapphire::World::Util::ActorFilterCone::conditionApplies( Entity::GameObject& actor )
{
  return contains( actor.getPos() );
}

bool Sapphire::World::Util::ActorFilterCone::contains( const Common::Vector3& targetPos ) const
{
  const auto heading = std::atan2( m_skillTargetPos.z - m_startPos.z, m_skillTargetPos.x - m_startPos.x );
  auto angleToCurrentTarget = std::atan2( targetPos.z - m_startPos.z, targetPos.x - m_startPos.x ) - heading;

  if( angleToCurrentTarget < -PI )
    angleToCurrentTarget += 2 * PI;
  else if( angleToCurrentTarget > PI )
    angleToCurrentTarget -= 2 * PI;

  if( m_startAngle > m_endAngle ) // start -> end wraps around
  {
    return angleToCurrentTarget >= m_startAngle || angleToCurrentTarget <= m_endAngle;
  }

  // Simple case where values don't warp around
  return angleToCurrentTarget >= m_startAngle && angleToCurrentTarget <= m_endAngle;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////
