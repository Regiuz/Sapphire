#pragma once

#include <array>
#include <memory>

#include "GroundMesh.h"
#include <Navi/NaviProvider.h>
#include "OfflineRoster.h"

namespace Sapphire::World
{
  // The territory owns and ticks the crowd. A party owns only its agent handles.
  class CompanionNavigation
  {
    using Position = Common::Vector3;

    struct Agent {
      int id = -1;
      uint64_t nextPlan = 0;
      uint64_t lastProgress = 0;
      Position goal{};
      Position anchor{};
      Position progressPoint{};
      Position lastPosition{};
      bool hasPosition = false;
      bool moving = false;
      float pace = 7.5f;
      float targetDistance = 0.f;
      int spacing = 0;
    };

    std::array< Agent, Common::OfflineRoster::suggestions.size() > m_agents{};
    std::shared_ptr< Common::Navi::NaviProvider > m_pNaviProvider;
    Common::Navi::GroundMesh m_ground;
    dtNavMeshQuery m_query;
    dtQueryFilter m_filter;
    bool m_ready = false;

    dtPolyRef project( const Position& point, Position& result ) const;
    bool followGround( Agent& agent, const Position& surface, Position& position ) const;
    bool chooseGoal( size_t slot, const Position& anchor, const Position& from, const Position& owner,
                     float targetDistance, Position& result ) const;

  public:
    explicit CompanionNavigation( std::shared_ptr< Common::Navi::NaviProvider > pProvider );
    ~CompanionNavigation();
    CompanionNavigation( const CompanionNavigation& ) = delete;
    CompanionNavigation& operator=( const CompanionNavigation& ) = delete;

    void remove( size_t slot );
    void stop( size_t slot );
    float getSpeed( size_t slot ) const { return m_pNaviProvider->getAgentSpeed( m_agents[ slot ].id ); }
    bool step( size_t slot, uint64_t tickCount, const Position& owner, const Position& focus, float targetDistance,
               Position& position, int spacing = 0 );
    bool hasLineOfSight( const Position& start, const Position& end ) const;
    static bool smokeTest( std::shared_ptr< Common::Navi::NaviProvider > pProvider, Position& start );
  };
}// namespace Sapphire::World
