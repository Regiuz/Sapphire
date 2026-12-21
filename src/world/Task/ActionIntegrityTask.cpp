#include "ActionIntegrityTask.h"

#include <Logging/Logger.h>
#include <Actor/Player.h>
#include <Actor/Chara.h>
#include <WorldServer.h>
#include <Service.h>
#include <Network/PacketWrappers/WarpPacket.h>
#include <StatusEffect/StatusEffect.h>

#include <utility>

using namespace Sapphire::World;
using namespace Sapphire::World::Manager;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets::Server;

ActionIntegrityTask::ActionIntegrityTask( uint32_t resultId, const Entity::CharaPtr& source, Entity::CharaPtr pTarget,
                                          const Action::ActionResultList& results, uint64_t delayTime ) :
  Task( delayTime ), m_resultId( resultId ), m_source( source ), m_territoryId( source->getTerritoryId() ),
  m_sourceGeneration( source->getImpactGeneration() ),
  m_targetGeneration( pTarget ? pTarget->getImpactGeneration() : 0 ),
  m_targetDeaths( pTarget ? pTarget->getDeathCount() : 0 ),
  m_pTarget( std::move( pTarget ) ), m_results( results )
{
}

void ActionIntegrityTask::onQueue()
{
//  Logger::debug( { __FUNCTION__ } );
}

void ActionIntegrityTask::execute()
{
  // IDs can be reused on a retry. A completed projectile may outlive its caster
  // (Self-destruct), but must never hit a revived or newly bound target.
  if( !m_pTarget || m_source->getTerritoryId() != m_territoryId ||
      m_pTarget->getTerritoryId() != m_territoryId ||
      m_source->getImpactGeneration() != m_sourceGeneration ||
      m_pTarget->getImpactGeneration() != m_targetGeneration ||
      m_pTarget->getDeathCount() != m_targetDeaths )
    return;

  // Observers and the packet's four status slots only affect serialization.
  for( const auto& result : m_results )
    if( result )
      result->execute();

  const auto inRangePlayers = m_pTarget->getInRangePlayerIds( true );
  if( inRangePlayers.empty() )
    return;

  auto& server = Common::Service< WorldServer >::ref();
  auto integrityPacket = makeZonePacket< FFXIVIpcActionIntegrity >( 0 );
  auto& data = integrityPacket->data();
  integrityPacket->setSourceActor( m_pTarget->getId() );

  for( int i = 0; i < 4; ++i )
    data.Status[ i ].Source = Common::INVALID_GAME_OBJECT_ID;

  int statusIdx = 0;
  for( auto& actionResult : m_results )
  {
    if( !actionResult )
      continue;

    if( ( actionResult->getCalcResultParam().Type == Common::TypeSetStatus ) ||
        ( actionResult->getCalcResultParam().Type == Common::TypeSetStatusMe ) )
    {
      // status is only init for 4 slots
      if( statusIdx >= 4 )
        break;

      auto pEffect = actionResult->getStatusEffect();
      if( !pEffect || actionResult->getTarget() != m_pTarget )
        continue;
      const auto live = m_pTarget->getStatusEffectMap();
      const auto it = live.find( pEffect->getSlot() );
      if( it == live.end() || it->second != pEffect )
        continue;
      auto& status = data.Status[ statusIdx++ ];
      status.Source = pEffect->getSrcActorId();
      status.Time = static_cast< float >( pEffect->getDuration() ) / 1000;
      status.Id = static_cast< uint16_t >( pEffect->getId() );
      status.Slot = static_cast< uint8_t >( pEffect->getSlot() );
      status.SystemParam = static_cast< int16_t >( pEffect->getParam() );
    }
  }

  data.Hp = m_pTarget->getHp();
  data.HpMax = m_pTarget->getMaxHp();
  data.Mp = m_pTarget->getMp();
  data.MpMax = m_pTarget->getMaxMp();
  data.Tp = m_pTarget->getTp();
  data.ResultId = m_resultId;
  data.Target = m_pTarget->getId();
  data.StatusCount = statusIdx;
  data.ClassJob = static_cast< uint8_t >( m_pTarget->getClass() );
  data.unknown_E0 = 0xE0;

  server.queueForPlayers( inRangePlayers, integrityPacket );

}

std::string ActionIntegrityTask::toString()
{
  return fmt::format( "ActionIntegrityTask: ResultId#{}, TargetId#{}, ElapsedTimeMs: {}", m_resultId, m_pTarget ? m_pTarget->getId() : 0, getDelayTimeMs() );
}


