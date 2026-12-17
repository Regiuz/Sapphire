#pragma once

#include "FieldQuest.h"

namespace Sapphire::ScriptAPI
{
  class AmbushGroupQuest : public FieldQuest
  {
  public:
    enum class Trigger
    {
      Bait,
      Wait
    };

    AmbushGroupQuest( uint32_t id, uint32_t giver, uint32_t object, Trigger trigger, std::array< uint32_t, 2 > layouts ) :
      FieldQuest( id, giver, giver, trigger == Trigger::Wait ? 6 : 4 ),
      m_object( object ),
      m_trigger( trigger ),
      m_layouts( layouts )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( quest.getSeq() != Seq1 )
        return FieldQuest::onTalk( quest, player, actorId );

      if( actorId != m_object )
        return;

      if( m_trigger == Trigger::Bait )
        eventMgr().playQuestScene( player, getId(), 2, NONE );
      else
        eventMgr().eventActionStart( player, getId(), 12,
          [ this ]( Entity::Player& player, uint32_t eventId, uint64_t additional )
          {
            eventMgr().playQuestScene( player, eventId, 3, NONE, bindSceneReturn( &AmbushGroupQuest::onAmbush ) );
          }, nullptr, 0 );
    }

    void onEventItem( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( quest.getSeq() == Seq1 && m_trigger == Trigger::Bait && actorId == m_object )
        eventMgr().playQuestScene( player, getId(), 3, NONE, bindSceneReturn( &AmbushGroupQuest::onAmbush ) );
    }

    void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
    {
      if( quest.getSeq() != Seq1 || bnpc.getTriggerOwnerId() != player.getId() )
        return;

      for( uint8_t i = 0; i < m_layouts.size(); ++i )
      {
        if( bnpc.getLayoutId() != m_layouts[ i ] || quest.getBitFlag16( i + 1 ) )
          continue;

        quest.setBitFlag16( i + 1, true );
        quest.setUI8AL( quest.getUI8AL() + 1 );
        eventMgr().sendEventNotice( player, getId(), 0, 2, quest.getUI8AL(), m_layouts.size() );
        if( quest.getUI8AL() == m_layouts.size() )
        {
          quest.setUI8BH( 0 );
          quest.setSeq( SeqFinish );
        }
        return;
      }
    }

  private:
    void accept( World::Quest& quest ) override
    {
      if( m_trigger == Trigger::Bait )
        quest.setUI8BH( 1 );
      quest.setSeq( Seq1 );
    }

    void onAmbush( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() != Seq1 || result.errorCode != Common::EVENT_SCENE_SUCCESS )
        return;

      for( uint8_t i = 0; i < m_layouts.size(); ++i )
      {
        if( !quest.getBitFlag16( i + 1 ) )
          spawnEnemy( player, m_layouts[ i ] );
      }
    }

    const uint32_t m_object;
    const Trigger m_trigger;
    const std::array< uint32_t, 2 > m_layouts;
  };
}
