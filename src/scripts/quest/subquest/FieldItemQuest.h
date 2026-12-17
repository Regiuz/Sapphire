#pragma once

#include "FieldQuest.h"

namespace Sapphire::ScriptAPI
{
  // Use one event item at each distinct site. The client tracks completed
  // sites by flag and reads the remaining stack from the next free counter.
  class FieldItemQuest : public FieldQuest
  {
  public:
    struct Site
    {
      uint32_t object;
      uint32_t enemyLayout{ 0 };
    };

    FieldItemQuest( uint32_t id, uint32_t giver, std::initializer_list< Site > sites ) :
      FieldQuest( id, giver, giver, static_cast< uint16_t >( 2 + 2 * sites.size() ) ),
      m_sites( sites )
    {
    }

    // Some quests use one shared progress counter and reserve an item for delivery.
    FieldItemQuest( uint32_t id, uint32_t giver, uint32_t recipient, std::initializer_list< Site > sites, TurnIn turnIn ) :
      FieldQuest( id, giver, recipient, static_cast< uint16_t >( 2 + 2 * sites.size() + ( turnIn == TurnIn::Trade ) ), turnIn ),
      m_sites( sites ),
      m_sharedCounter( true ),
      m_reserve( turnIn == TurnIn::Trade ? 1 : 0 )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( quest.getSeq() != Seq1 )
        return FieldQuest::onTalk( quest, player, actorId );

      for( uint8_t i = 0; i < m_sites.size(); ++i )
      {
        if( m_sites[ i ].object == actorId && !quest.getBitFlag8( i + 1 ) )
          eventMgr().playQuestScene( player, getId(), 2 + i * 2, NONE );
      }
    }

    void onEventItem( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( quest.getSeq() != Seq1 )
        return;

      for( uint8_t i = 0; i < m_sites.size(); ++i )
      {
        if( m_sites[ i ].object != actorId || quest.getBitFlag8( i + 1 ) )
          continue;

        eventMgr().playQuestScene( player, getId(), 3 + i * 2, NONE,
          [ this, i ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result ) {
            if( result.errorCode != Common::EVENT_SCENE_SUCCESS || quest.getSeq() != Seq1 || quest.getBitFlag8( i + 1 ) )
              return;

            if( m_sites[ i ].enemyLayout )
              spawnEnemy( player, m_sites[ i ].enemyLayout );
            else
              completeSite( quest, player, i );
          } );
        return;
      }
    }

    void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
    {
      if( quest.getSeq() != Seq1 || bnpc.getTriggerOwnerId() != player.getId() )
        return;

      for( uint8_t i = 0; i < m_sites.size(); ++i )
      {
        if( m_sites[ i ].enemyLayout && m_sites[ i ].enemyLayout == bnpc.getLayoutId() && !quest.getBitFlag8( i + 1 ) )
          completeSite( quest, player, i );
      }
    }

  private:
    void accept( World::Quest& quest ) override
    {
      setRemaining( quest, static_cast< uint8_t >( m_sites.size() ) );
      quest.setSeq( Seq1 );
    }

    void setRemaining( World::Quest& quest, uint8_t count ) const
    {
      if( m_sharedCounter )
        quest.setUI8BH( count + m_reserve );
      else if( m_sites.size() == 2 )
        quest.setUI8BL( count );
      else
        quest.setUI8CH( count );
    }

    void completeSite( World::Quest& quest, Entity::Player& player, uint8_t index )
    {
      quest.setBitFlag8( index + 1, true );
      const auto count = static_cast< uint8_t >( ( m_sharedCounter ? quest.getUI8AL() : quest.getUI8AH() ) + 1 );
      if( m_sharedCounter )
        quest.setUI8AL( count );
      else
        quest.setUI8AH( count );
      setRemaining( quest, static_cast< uint8_t >( m_sites.size() - count ) );
      eventMgr().sendEventNotice( player, getId(), 0, 2, count, m_sites.size() );
      if( count == m_sites.size() )
        quest.setSeq( SeqFinish );
    }

    const std::vector< Site > m_sites;
    const bool m_sharedCounter{ false };
    const uint8_t m_reserve{ 0 };
  };
}
