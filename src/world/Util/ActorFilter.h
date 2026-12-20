#ifndef _WORLD_UTIL_H
#define _WORLD_UTIL_H

#include <stdint.h>
#include <string>
#include <functional>
#include <ForwardsZone.h>
#include <Util/Util.h>

namespace Sapphire::World::Util
{
  class ActorFilter
  {
  public:
    ActorFilter() = default;
    virtual ~ActorFilter() = default;
    virtual bool conditionApplies( Entity::GameObject& actor ) = 0;
    virtual bool contains( const Common::Vector3& pos ) const { return false; }
  };

  using ActorFilterPtr = std::shared_ptr< ActorFilter >;

  /////////////////////////////////////////////////////////////////////////////
 
  class ActorFilterInRange : public ActorFilter
  {
    Common::Vector3 m_aoePos;
    float m_radius;
    float m_innerRadius;
  public:
    ActorFilterInRange( Common::Vector3 aoePos, float range, float innerRadius = 0.f );
    bool conditionApplies( Entity::GameObject& actor ) override;
    bool contains( const Common::Vector3& pos ) const override;
  };

  /////////////////////////////////////////////////////////////////////////////

  class ActorFilterSingleTarget : public ActorFilter
  {
    uint32_t m_actorId;

  public:
    explicit ActorFilterSingleTarget( uint32_t actorId );
    bool conditionApplies( Entity::GameObject& actor ) override;
  };
  
  /////////////////////////////////////////////////////////////////////////////

  class ActorFilterBox : public ActorFilter
  {
    Common::Vector3 m_aoePos;
    Common::Vector3 m_direction;
    float m_width;
    float m_length;
  public:
    ActorFilterBox( Common::Vector3 origin, Common::Vector3 direction, float width, float length );
    bool conditionApplies( Entity::GameObject& actor ) override;
    bool contains( const Common::Vector3& pos ) const override;
  };

  /////////////////////////////////////////////////////////////////////////////

  class ActorFilterCone : public ActorFilter
  {
    Common::Vector3 m_startPos;
    Common::Vector3 m_skillTargetPos;
    float m_startAngle;
    float m_endAngle;

  public:
    explicit ActorFilterCone( Common::Vector3 startPos, Common::Vector3 skillTargetPos, float startAngle, float endAngle );
    bool conditionApplies( Entity::GameObject& actor ) override;
    bool contains( const Common::Vector3& pos ) const override;
  };
}

#endif
