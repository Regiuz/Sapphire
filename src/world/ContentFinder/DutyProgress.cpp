#include "DutyProgress.h"

#include <Logging/Logger.h>
#include <Network/CommonActorControl.h>
#include <fstream>
#include <nlohmann/json.hpp>

#include "Actor/Player.h"
#include "Network/Util/PacketUtil.h"

using namespace Sapphire;
using namespace Sapphire::World;

namespace
{
  // Only offer the next guildhest when it has a playable route.
  constexpr uint32_t firstGuildhest = 10001;
  constexpr uint32_t lastGuildhestInChain = 10014;

  struct DutyQuest {
    uint16_t questId;
    uint32_t contentId;
    uint8_t unlockSeq;
    uint8_t clearSeq;
    uint32_t exitPopRange;
  };

  const std::vector< DutyQuest >& dutyQuests()
  {
    static const auto quests = [] {
      std::vector< DutyQuest > entries;
      try
      {
        std::ifstream input( "data/dutyQuests.json" );
        if( !input )
        {
          Logger::error( "Cannot open data/dutyQuests.json. Quest duty unlocks are unavailable." );
          return entries;
        }
        for( const auto& row : nlohmann::json::parse( input ) )
        {
          const auto questId = row.at( "questId" ).get< uint32_t >();
          entries.push_back( { static_cast< uint16_t >( questId ), row.at( "instanceContentId" ).get< uint32_t >(),
                               row.at( "unlockSeq" ).get< uint8_t >(), row.at( "clearSeq" ).get< uint8_t >(),
                               row.value( "exitPopRange", 0u ) } );
        }
      } catch( const nlohmann::json::exception& e )
      {
        Logger::error( "Cannot load data/dutyQuests.json: {}", e.what() );
        entries.clear();
      }
      return entries;
    }();
    return quests;
  }

  // The six 3.3 banks have independent byte capacities. IDs start at one in each bank.
  std::pair< size_t, uint8_t > flagFor( uint32_t contentId )
  {
    struct Bank {
      uint32_t first;
      uint32_t count;
      size_t offset;
    };
    static constexpr Bank banks[] = {
            { 30001, 38, 0 },
            { 1, 46, 28 },
            { 10001, 14, 46 },
            { 20001, 42, 56 },
            { 40001, 12, 62 },
            { 50001, 5, 64 } };
    for( const auto& bank : banks )
    {
      const auto bit = contentId - bank.first;
      if( bit < bank.count )
        return { bank.offset + bit / 8, static_cast< uint8_t >( 1u << ( bit % 8 ) ) };
    }
    return { 0, 0 };
  }

  bool setFlag( DutyProgress::Flags& flags, uint32_t contentId )
  {
    const auto [ index, mask ] = flagFor( contentId );
    if( !mask || ( flags[ index ] & mask ) )
      return false;
    flags[ index ] |= mask;
    return true;
  }
}// namespace

const DutyProgress::Flags& DutyProgress::unlocks() const
{
  return m_unlocks;
}

const DutyProgress::Flags& DutyProgress::clears() const
{
  return m_clears;
}

bool DutyProgress::isUnlocked( uint32_t contentId ) const
{
  const auto [ index, mask ] = flagFor( contentId );
  return ( m_unlocks[ index ] & mask ) != 0;
}

bool DutyProgress::isCleared( uint32_t contentId ) const
{
  const auto [ index, mask ] = flagFor( contentId );
  return ( m_clears[ index ] & mask ) != 0;
}

void DutyProgress::load( const std::vector< uint8_t >& unlocks, const std::vector< uint8_t >& clears )
{
  m_unlocks.fill( 0 );
  m_clears.fill( 0 );
  if( unlocks.size() == m_unlocks.size() )
    std::copy( unlocks.begin(), unlocks.end(), m_unlocks.begin() );
  if( clears.size() == m_clears.size() )
    std::copy( clears.begin(), clears.end(), m_clears.begin() );
}

void DutyProgress::restore( Entity::Player& player )
{
  // Existing characters may already be past an unlock or turn-in.
  for( const auto& entry : dutyQuests() )
  {
    auto quest = player.getQuest( entry.questId );
    const bool finished = player.isQuestCompleted( entry.questId );
    if( finished || ( entry.unlockSeq && quest && quest->getSeq() >= entry.unlockSeq ) )
      setFlag( m_unlocks, entry.contentId );
    if( entry.clearSeq && ( finished || ( quest && quest->getSeq() >= entry.clearSeq ) ) )
      setFlag( m_clears, entry.contentId );
  }
  for( auto id = firstGuildhest; id < lastGuildhestInChain; ++id )
    if( isCleared( id ) )
      setFlag( m_unlocks, id + 1 );
}

void DutyProgress::onQuest( Entity::Player& player, const Quest& quest )
{
  for( const auto& entry : dutyQuests() )
  {
    if( entry.unlockSeq && quest.getId() == entry.questId && quest.getSeq() >= entry.unlockSeq )
      unlock( player, entry.contentId );
  }
}

bool DutyProgress::unlock( Entity::Player& player, uint32_t contentId )
{
  if( !setFlag( m_unlocks, contentId ) )
    return false;
  Network::Util::Packet::sendActorControlSelf( player, player.getId(), Network::ActorControl::SetContentOpenFlag, contentId, 1 );
  return true;
}

bool DutyProgress::complete( Entity::Player& player, uint32_t contentId )
{
  if( !isUnlocked( contentId ) )
    return false;
  const bool firstClear = setFlag( m_clears, contentId );
  if( firstClear )
    Network::Util::Packet::sendActorControlSelf( player, player.getId(), Network::ActorControl::SetContentClearFlag, contentId, 1 );
  if( contentId >= firstGuildhest && contentId < lastGuildhestInChain )
    unlock( player, contentId + 1 );

  // A repeated clear can still satisfy a quest that was abandoned and accepted again.
  for( const auto& entry : dutyQuests() )
  {
    if( !entry.clearSeq || entry.contentId != contentId )
      continue;
    if( auto quest = player.getQuest( entry.questId ); quest && quest->getSeq() == entry.unlockSeq )
    {
      // Only a clear that advances the quest changes this player's destination.
      if( entry.exitPopRange && !player.setInstanceReturn( entry.exitPopRange ) )
        Logger::warn( "Duty {} has no return point for range {}", contentId, entry.exitPopRange );
      quest->setSeq( entry.clearSeq );
      player.updateQuest( *quest );
    }
  }
  return firstClear;
}
