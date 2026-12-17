#pragma once

#include "../../../subquest/GuardedObjective.h"

namespace Sapphire::ScriptAPI
{
  class CourageOfStone : public GuardedObjective
  {
  public:
    struct Trial
    {
      uint32_t range;
      uint32_t stone;
      std::array< uint32_t, 2 > enemies;
    };

    CourageOfStone( uint32_t id, Trial nakedRock, Trial spirithold ) :
      GuardedObjective( id, Ywain, Ywain, 13, TurnIn::Trade ),
      m_trials{ nakedRock, spirithold }
    {
    }

    void onWithinRange( World::Quest& quest, Entity::Player& player, uint32_t eventId, uint32_t range,
                        float x, float y, float z ) override
    {
      if( !isTrial( quest, player ) || quest.getUI8AL() >= 2 )
        return;

      if( m_trials[ quest.getSeq() - 1 ].range == range )
        eventMgr().playQuestScene( player, getId(), quest.getSeq() == Seq1 ? 2 : 7, NONE,
                                   bindSceneReturn( &CourageOfStone::onAmbush ) );
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( player.getClass() != Common::ClassJob::Lancer )
        return;

      if( !isTrial( quest, player ) )
        return FieldQuest::onTalk( quest, player, actorId );

      if( m_trials[ quest.getSeq() - 1 ].stone != actorId )
        return;

      const bool first = quest.getSeq() == Seq1;
      if( quest.getUI8AL() < 2 )
        eventMgr().playQuestScene( player, getId(), first ? 3 : 8, NONE, bindSceneReturn( &CourageOfStone::onAmbush ) );
      else
        search( player, 7, first ? 4 : 9, bindSceneReturn( &CourageOfStone::onStone ), first ? SET_BASE | HIDE_HOTBAR : NONE );
    }

    void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
    {
      if( isTrial( quest, player ) && credit( quest, player, bnpc, m_trials[ quest.getSeq() - 1 ].enemies, offset( quest ) ) )
        quest.setUI8AL( quest.getUI8AL() + 1 );
    }

  private:
    static constexpr uint32_t Ywain = 1000254;
    const std::array< Trial, 2 > m_trials;

    bool isTrial( World::Quest& quest, Entity::Player& player ) const
    {
      return ( quest.getSeq() == Seq1 || quest.getSeq() == Seq2 ) && player.getClass() == Common::ClassJob::Lancer;
    }

    uint8_t offset( World::Quest& quest ) const
    {
      return quest.getSeq() == Seq1 ? 0 : 2;
    }

    void onAmbush( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( result.errorCode == Common::EVENT_SCENE_SUCCESS && isTrial( quest, player ) )
        summon( quest, player, m_trials[ quest.getSeq() - 1 ].enemies, offset( quest ) );
    }

    void onStone( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( !isTrial( quest, player ) || quest.getUI8AL() != 2 || result.errorCode != Common::EVENT_SCENE_SUCCESS )
        return;

      quest.setUI8AL( 0 );
      quest.setUI8BH( 1 );
      quest.setSeq( quest.getSeq() == Seq1 ? Seq2 : SeqFinish );
    }

    void reward( Entity::Player& player, uint32_t choice ) override
    {
      if( !player.hasReward( Common::UnlockEntry::GearSets ) )
        player.addGearSet();
      FieldQuest::reward( player, choice );
    }
  };
}
