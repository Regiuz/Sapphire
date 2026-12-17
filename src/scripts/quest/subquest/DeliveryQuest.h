#pragma once

#include "FieldQuest.h"

namespace Sapphire::ScriptAPI
{
  class DeliveryQuest : public FieldQuest
  {
  public:
    DeliveryQuest( uint32_t questId, uint32_t giver, uint32_t recipient, TurnIn turnIn ) :
      FieldQuest( questId, giver, recipient, turnIn == TurnIn::Trade ? 3 : 2, turnIn ),
      m_hasItem( turnIn == TurnIn::Trade )
    {
    }

    DeliveryQuest( uint32_t questId, uint32_t giver, uint32_t recipient, uint32_t object, uint32_t action ) :
      FieldQuest( questId, giver, recipient, 5, TurnIn::Trade ),
      m_object( object ),
      m_action( action ),
      m_hasItem( true )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( quest.getSeq() == Seq1 && m_object && actorId == m_object )
      {
        eventMgr().eventActionStart( player, getId(), m_action,
          [ this ]( Entity::Player& player, uint32_t eventId, uint64_t additional )
          {
            eventMgr().playQuestScene( player, eventId, 3, NONE, bindSceneReturn( &DeliveryQuest::onGather ) );
          }, nullptr, 0 );
      }
      else
        FieldQuest::onTalk( quest, player, actorId );
    }

  private:
    void accept( World::Quest& quest ) override
    {
      if( !m_object && m_hasItem )
        quest.setUI8BH( 1 );
      quest.setSeq( m_object ? Seq1 : SeqFinish );
    }

    void onGather( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() == Seq1 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
      {
        quest.setUI8BH( 1 );
        quest.setSeq( SeqFinish );
      }
    }

    const uint32_t m_object{ 0 };
    const uint32_t m_action{ 0 };
    const bool m_hasItem;
  };
}
