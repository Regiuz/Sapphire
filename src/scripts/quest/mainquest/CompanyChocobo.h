#pragma once

#include "../subquest/FieldQuest.h"
#include <Manager/PlayerMgr.h>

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
        startNaming( player );
      else if( quest.getSeq() == Seq2 && actorId == m_keeper )
        eventMgr().playQuestScene( player, getId(), 5, HIDE_HOTBAR );
      else
        FieldQuest::onTalk( quest, player, actorId );
    }

  private:
    void onTrade( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() != Seq1 || !confirmed( result ) )
        return;

      // NpcTrade has already moved the selected issuance out of the player's bags.
      if( !player.collectHandInItems( { m_issuance } ) )
      {
        World::Manager::PlayerMgr::sendUrgent( player, "Please hand over your Grand Company's chocobo issuance." );
        return;
      }

      // The client reuses this counter for each objective. A value of one
      // checks off naming and disables the chocobo's talk event in sequence 2.
      quest.setUI8AL( 0 );
      quest.setSeq( Seq2 );
      eventMgr().playQuestScene( player, getId(), 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI );
    }

    void startNaming( Entity::Player& player )
    {
      eventMgr().playQuestScene( player, getId(), 4, HIDE_HOTBAR );
      auto event = player.getEvent( getId() );
      if( !event )
        return;

      // SetMyChocoboName pauses scene 4 for a boolean reply. Keep the candidate
      // on this event until the client finishes the scene or cancels it.
      event->setSceneStringYieldCallback(
        [ id = getId(), company = m_company ]( Entity::Player& player, uint8_t request,
                                              const std::string& name ) -> std::vector< uint32_t >
        {
          constexpr uint8_t setMyChocoboName = 231;
          auto active = player.getEvent( id );
          auto quest = player.getQuest( id );
          if( request != setMyChocoboName || !active || !quest || quest->getSeq() != Seq2 || player.getGc() != company )
            return { 0 };

          active->setQuestEventReturnCallback( nullptr );
          if( name.size() > 20 || name.find_first_not_of( "'-" ) == std::string::npos ||
              name.find_first_not_of( "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz'-" ) != std::string::npos )
            return { 0 };

          active->setQuestEventReturnCallback(
            [ name ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
            {
              if( quest.getSeq() != Seq2 || result.errorCode != Common::EVENT_SCENE_SUCCESS )
                return;
              player.setBuddyName( name );
              quest.setUI8AL( 1 );
              quest.setSeq( SeqFinish );
            } );
          return { 1 };
        } );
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
