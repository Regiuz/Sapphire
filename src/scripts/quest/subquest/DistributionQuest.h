#pragma once

#include "FieldQuest.h"

namespace Sapphire::ScriptAPI
{
  // Each recipient has a trade scene followed by a response scene.
  class DistributionQuest : public FieldQuest
  {
  public:
    DistributionQuest( uint32_t id, uint32_t giver, uint16_t rewardScene, std::initializer_list< uint32_t > recipients ) :
      FieldQuest( id, giver, giver, rewardScene ),
      m_recipients( recipients )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( quest.getSeq() != Seq1 )
        return FieldQuest::onTalk( quest, player, actorId );

      for( uint8_t i = 0; i < m_recipients.size(); ++i )
      {
        if( actorId == m_recipients[ i ] && !quest.getBitFlag8( i + 1 ) )
        {
          eventMgr().playQuestScene( player, getId(), 2 + i * 2, HIDE_HOTBAR,
            [ this, i ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result ) {
              if( !confirmed( result ) || quest.getSeq() != Seq1 || quest.getBitFlag8( i + 1 ) )
                return;

              eventMgr().playQuestScene( player, getId(), 3 + i * 2, HIDE_HOTBAR,
                                         bindSceneReturn( &DistributionQuest::onDelivered ) );
            } );
          return;
        }
      }
    }

  private:
    void accept( World::Quest& quest ) override
    {
      if( m_recipients.size() == 1 )
        quest.setUI8BH( 1 );
      else
        quest.setUI8CH( static_cast< uint8_t >( m_recipients.size() ) );
      quest.setSeq( Seq1 );
    }

    void onDelivered( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( result.errorCode != Common::EVENT_SCENE_SUCCESS || quest.getSeq() != Seq1 )
        return;

      const auto index = static_cast< uint8_t >( ( result.sceneId - 1 ) / 2 );
      if( !index || index > m_recipients.size() || quest.getBitFlag8( index ) )
        return;

      quest.setBitFlag8( index, true );
      if( m_recipients.size() == 1 )
      {
        quest.setUI8BH( 0 );
        quest.setSeq( SeqFinish );
        return;
      }

      const auto count = static_cast< uint8_t >( quest.getUI8AH() + 1 );
      quest.setUI8AH( count );
      quest.setUI8CH( static_cast< uint8_t >( m_recipients.size() - count ) );
      eventMgr().sendEventNotice( player, getId(), 0, 2, count, m_recipients.size() );
      if( count == m_recipients.size() )
        quest.setSeq( SeqFinish );
    }

    const std::vector< uint32_t > m_recipients;
  };
}
