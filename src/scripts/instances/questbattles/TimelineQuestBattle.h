#pragma once

#include <Actor/Player.h>
#include <ScriptObject.h>
#include <Territory/QuestBattle.h>

namespace Sapphire::ScriptAPI
{
  class TimelineQuestBattle : public QuestBattleScript
  {
  public:
    TimelineQuestBattle( uint32_t battle, const std::string& timeline, Common::Vector3 start,
                         uint8_t sequence, uint8_t next ) :
      QuestBattleScript( battle ),
      m_timeline( "questbattles/" + timeline ),
      m_start( start ),
      m_sequence( sequence ),
      m_next( next )
    {
    }

    void onInit( QuestBattle& instance ) override
    {
      instance.setTimeline( m_timeline, 0 );
    }

    void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
    {
      player.setPos( m_start );
    }

    void onDutyComplete( QuestBattle& instance, Entity::Player& player ) override
    {
      auto pQuest = player.getQuest( instance.getQuestId() );
      if( !pQuest || pQuest->getSeq() != m_sequence )
        return;

      pQuest->setSeq( m_next );
      player.updateQuest( *pQuest );
    }

  private:
    const std::string m_timeline;
    const Common::Vector3 m_start;
    const uint8_t m_sequence;
    const uint8_t m_next;
  };
}
