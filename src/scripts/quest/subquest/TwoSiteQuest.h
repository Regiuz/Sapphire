#pragma once

#include "FieldQuest.h"

namespace Sapphire::ScriptAPI
{
  // One search at each of two locations. Some searches require clearing an ambush.
  class TwoSiteQuest : public FieldQuest
  {
  public:
    struct Site
    {
      uint32_t object;
      uint32_t enemy{ 0 };
    };

    TwoSiteQuest( uint32_t id, uint32_t giver, uint32_t recipient, uint32_t action, Site first, Site second ) :
      FieldQuest( id, giver, recipient, 3 ),
      m_giver( giver ),
      m_action( action ),
      m_sites{ first, second }
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( quest.getSeq() == Seq0 && actorId == m_giver )
        eventMgr().playQuestScene( player, getId(), 0, HIDE_HOTBAR, bindSceneReturn( &TwoSiteQuest::onStart ) );
      else if( quest.getSeq() == SeqFinish )
        FieldQuest::onTalk( quest, player, actorId );
      else if( quest.getSeq() == Seq1 )
      {
        for( uint8_t i = 0; i < m_sites.size(); ++i )
        {
          if( actorId != m_sites[ i ].object || quest.getBitFlag8( i + 1 ) )
            continue;

          eventMgr().eventActionStart( player, getId(), m_action,
            [ this, i ]( Entity::Player& player, uint32_t eventId, uint64_t additional )
            {
              eventMgr().playQuestScene( player, eventId, 100 - i * 2, NONE,
                [ this, i ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result ) {
                  if( result.errorCode != Common::EVENT_SCENE_SUCCESS || quest.getSeq() != Seq1 || quest.getBitFlag8( i + 1 ) )
                    return;

                  if( m_sites[ i ].enemy )
                    spawnEnemy( player, m_sites[ i ].enemy );
                  else
                    completeSite( quest, player, i );
                } );
            }, nullptr, 0 );
          return;
        }
      }
    }

    void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
    {
      if( quest.getSeq() != Seq1 || bnpc.getTriggerOwnerId() != player.getId() )
        return;

      for( uint8_t i = 0; i < m_sites.size(); ++i )
      {
        if( m_sites[ i ].enemy && m_sites[ i ].enemy == bnpc.getLayoutId() && !quest.getBitFlag8( i + 1 ) )
          completeSite( quest, player, i );
      }
    }

  private:
    void onStart( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() == Seq0 && confirmed( result ) )
        quest.setSeq( Seq1 );
    }

    void completeSite( World::Quest& quest, Entity::Player& player, uint8_t index )
    {
      quest.setBitFlag8( index + 1, true );
      const uint8_t count = quest.getBitFlag8( 1 ) + quest.getBitFlag8( 2 );
      if( m_sites[ index ].enemy )
      {
        if( index == 0 )
          quest.setUI8AL( 1 );
        else
          quest.setUI8BL( 1 );
        quest.setUI8AH( count );
      }
      else
        quest.setUI8AL( count );

      eventMgr().sendEventNotice( player, getId(), 0, 2, count, 2 );
      if( count == 2 )
        quest.setSeq( SeqFinish );
    }

    const uint32_t m_giver;
    const uint32_t m_action;
    const std::array< Site, 2 > m_sites;
  };
}
