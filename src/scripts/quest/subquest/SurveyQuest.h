#pragma once

#include "FieldQuest.h"

namespace Sapphire::ScriptAPI
{
  // Each site has its own objective flag. The aggregate count and event item
  // stack are separate, and the trade scene reads the stack from UI8BH.
  class SurveyQuest : public FieldQuest
  {
  public:
    using Counter = void ( World::Quest::* )( uint8_t );

    struct Site
    {
      uint32_t object;
      Counter counter;
      uint32_t enemy{ 0 };
      uint32_t action{ 1 };
    };

    SurveyQuest( uint32_t id, uint32_t giver, uint32_t recipient, std::initializer_list< Site > sites,
                 Counter stack, uint32_t guide = 0 ) :
      FieldQuest( id, giver, recipient, static_cast< uint16_t >( 2 + 2 * sites.size() + ( stack != nullptr ) + ( guide != 0 ) ),
                  stack ? TurnIn::Trade : TurnIn::Talk ),
      m_sites( sites ),
      m_stack( stack ),
      m_guide( guide )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( m_guide && quest.getSeq() == Seq1 && actorId == m_guide )
      {
        eventMgr().playQuestScene( player, getId(), 2, HIDE_HOTBAR, bindSceneReturn( &SurveyQuest::onGuide ) );
        return;
      }

      if( quest.getSeq() != surveySequence() )
        return FieldQuest::onTalk( quest, player, actorId );

      for( uint8_t i = 0; i < m_sites.size(); ++i )
      {
        if( m_sites[ i ].object != actorId || quest.getBitFlag8( i + 1 ) )
          continue;

        search( player, m_sites[ i ].action, ( m_guide ? 4 : 3 ) + 2 * i,
          [ this, i ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
          {
            if( result.errorCode != Common::EVENT_SCENE_SUCCESS || quest.getSeq() != surveySequence() ||
                quest.getBitFlag8( i + 1 ) )
              return;

            if( m_sites[ i ].enemy )
              spawnEnemy( player, m_sites[ i ].enemy );
            else
              complete( quest, player, i );
          } );
        return;
      }
    }

    void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
    {
      if( quest.getSeq() != surveySequence() || bnpc.getTriggerOwnerId() != player.getId() )
        return;

      for( uint8_t i = 0; i < m_sites.size(); ++i )
      {
        if( m_sites[ i ].enemy && m_sites[ i ].enemy == bnpc.getLayoutId() && !quest.getBitFlag8( i + 1 ) )
          complete( quest, player, i );
      }
    }

  private:
    Sequence surveySequence() const
    {
      return m_guide ? Seq2 : Seq1;
    }

    void onGuide( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() == Seq1 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
        quest.setSeq( Seq2 );
    }

    void complete( World::Quest& quest, Entity::Player& player, uint8_t i )
    {
      quest.setBitFlag8( i + 1, true );
      ( quest.*m_sites[ i ].counter )( 1 );
      const auto count = static_cast< uint8_t >( quest.getUI8AH() + 1 );
      quest.setUI8AH( count );
      if( m_stack )
        ( quest.*m_stack )( count );
      eventMgr().sendEventNotice( player, getId(), m_guide ? 1 : 0, 2, count, m_sites.size() );
      if( count == m_sites.size() )
      {
        if( m_stack )
        {
          ( quest.*m_stack )( 0 );
          quest.setUI8BH( count );
        }
        quest.setSeq( SeqFinish );
      }
    }

    const std::vector< Site > m_sites;
    const Counter m_stack;
    const uint32_t m_guide;
  };
}
