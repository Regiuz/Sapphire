#pragma once

#include "FieldQuest.h"

namespace Sapphire::ScriptAPI
{
  class InterviewQuest : public FieldQuest
  {
  public:
    InterviewQuest( uint32_t id, uint32_t giver, uint32_t first, uint32_t second = 0 ) :
      FieldQuest( id, giver, giver, second ? 4 : 3 ),
      m_first( first ),
      m_second( second )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( quest.getSeq() != Seq1 )
        return FieldQuest::onTalk( quest, player, actorId );

      if( actorId != m_first && ( !m_second || actorId != m_second ) )
        return;

      const uint8_t index = actorId == m_first ? 1 : 2;
      if( quest.getBitFlag8( index ) )
        return;

      eventMgr().playQuestScene( player, getId(), index + 1, HIDE_HOTBAR,
        [ this, index ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
        {
          if( result.errorCode != Common::EVENT_SCENE_SUCCESS || quest.getSeq() != Seq1 || quest.getBitFlag8( index ) )
            return;

          quest.setBitFlag8( index, true );
          if( index == 1 )
            quest.setUI8AL( 1 );
          else
            quest.setUI8BH( 1 );
          eventMgr().sendEventNotice( player, getId(), index - 1, 0, 0, 0 );
          if( quest.getUI8AL() && ( !m_second || quest.getUI8BH() ) )
            quest.setSeq( SeqFinish );
        } );
    }

  private:
    const uint32_t m_first;
    const uint32_t m_second;
  };
}
