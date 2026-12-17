#pragma once

#include "../subquest/FieldQuest.h"

namespace Sapphire::ScriptAPI
{
  class CompanyChocobo : public FieldQuest
  {
  public:
    CompanyChocobo( uint32_t id, uint8_t company, uint32_t officer, uint32_t keeper, uint32_t chocobo, uint32_t issuance ) :
      FieldQuest( id, officer, keeper, 6, TurnIn::Talk, Offer::Combined ),
      m_company( company ),
      m_keeper( keeper ),
      m_chocobo( chocobo ),
      m_issuance( issuance )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( player.getGc() != m_company )
        return;

      if( quest.getSeq() == Seq1 && actorId == m_keeper )
        eventMgr().playQuestScene( player, getId(), 1, HIDE_HOTBAR, bindSceneReturn( &CompanyChocobo::onTrade ) );
      else if( quest.getSeq() == Seq2 && actorId == m_chocobo )
        eventMgr().playQuestScene( player, getId(), 4, HIDE_HOTBAR, bindSceneReturn( &CompanyChocobo::onName ) );
      else
        FieldQuest::onTalk( quest, player, actorId );
    }

  private:
    void onTrade( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() != Seq1 || !confirmed( result ) || !player.removeItem( m_issuance ) )
        return;

      quest.setUI8AL( 1 );
      quest.setSeq( Seq2 );
      eventMgr().playQuestScene( player, getId(), 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI );
    }

    void onName( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() == Seq2 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
        quest.setSeq( SeqFinish );
    }

    void reward( Entity::Player& player, uint32_t choice ) override
    {
      FieldQuest::reward( player, choice );
      if( player.isQuestCompleted( getId() & 0xFFFF ) && !player.hasMount( 1 ) )
        player.unlockMount( 1 );
    }

    const uint8_t m_company;
    const uint32_t m_keeper;
    const uint32_t m_chocobo;
    const uint32_t m_issuance;
  };
}
