#ifndef _STATUSEFFECT_H_
#define _STATUSEFFECT_H_

#include <ForwardsCommon.h>
#include "ForwardsZone.h"
#include "Action/ActionLut.h"

namespace Sapphire {
namespace StatusEffect {


class StatusEffect
{
public:
  StatusEffect( uint32_t id, Entity::CharaPtr sourceActor, Entity::CharaPtr targetActor,
                uint32_t duration, const std::vector< World::Action::StatusModifier >& modifiers, uint32_t flag, uint32_t tickRate );

  StatusEffect( uint32_t id, Entity::CharaPtr sourceActor, Entity::CharaPtr targetActor,
                uint32_t duration, const std::vector< World::Action::StatusModifier >& modifiers, const World::Action::GroundAOE& groundAOE,
                uint32_t flag, uint32_t tickRate );

  StatusEffect( uint32_t id, Entity::CharaPtr sourceActor, Entity::CharaPtr targetActor,
                uint32_t duration, uint32_t tickRate );

  ~StatusEffect();

  void onTick();

  const std::unordered_map< Common::ParamModifier, int32_t >& getModifiers() const;

  void setModifier( Common::ParamModifier paramModifier, int32_t value );

  void delModifier( Common::ParamModifier paramModifier );

  void applyStatus();

  void removeStatus();

  uint32_t getId() const;

  uint32_t getDuration() const;
  void setDuration( uint32_t duration ) { m_duration = duration; }

  uint32_t getTickRate() const;

  uint32_t getSrcActorId() const;
  Entity::CharaPtr getSrcActor() const;

  uint32_t getTargetActorId() const;

  uint64_t getLastTickMs() const;

  uint64_t getStartTimeMs() const;

  uint16_t getParam() const;

  uint32_t getFlag() const;

  const std::vector< World::Action::StatusModifier >& getStatusModifiers() const;

  void setLastTick( uint64_t lastTick );

  void setParam( uint16_t param );

  // Keep the full combat total on this particular application. The wire
  // parameter only has 16 bits and is also used for the effect strength.
  void accumulate( uint32_t amount ) { m_total += amount; }
  uint64_t total() const { return m_total; }

  void setFlag( uint32_t flag );

  void registerTickEffect( Common::ParamModifier type, uint32_t param );

  std::pair< Common::ParamModifier, uint32_t > getTickEffect();

  const std::string& getName() const;

  uint8_t getSlot() const;
  void setSlot( uint8_t slot );

  void refresh( uint32_t newDuration );

private:
  uint32_t m_id;
  Entity::CharaPtr m_sourceActor;
  Entity::CharaPtr m_targetActor;
  uint32_t m_duration;
  uint64_t m_startTime;
  uint32_t m_tickRate;
  uint64_t m_lastTick;
  uint16_t m_param{};
  uint64_t m_total{};
  uint32_t m_flag;
  std::string m_name;
  std::pair< Common::ParamModifier, uint32_t > m_currTickEffect;
  std::vector< World::Action::StatusModifier > m_statusModifiers{};
  World::Action::GroundAOE m_groundAOE{};
  std::unordered_map< Common::ParamModifier, int32_t > m_modifiers;
  uint8_t m_slot;

  void refresh();
};

}
}

#endif
