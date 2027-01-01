#include <cstdint>
#include "ForwardsZone.h"
#include "Actor/BNpc.h"
#include "State.h"
#include "AI/EnemySkills.h"

#pragma once

namespace Sapphire::World::AI::Fsm
{
  class StateCombat : public State
  {
  private:
    EnemySkills m_skills;
    uint64_t m_lastTick{ 0 };
    uint64_t m_lastMoveTime{ 0 };
    uint64_t m_lastRotTime{ 0 };
    uint32_t m_routeTarget{ 0 };
    Common::Vector3 m_lastRoutePos{};
    uint64_t m_lastProgress{ 0 };
    uint64_t m_unreachableSince{ 0 }, m_nextRouteCheck{ 0 }, m_routeRevision{ 0 };
  public:
    virtual ~StateCombat() = default;

    void onUpdate( Entity::GameObjectPtr& pEntity, uint64_t tickCount ) override;
    void onEnter( Entity::GameObjectPtr& pEntity ) override;
    void onExit( Entity::GameObjectPtr& pEntity ) override;

  };
}