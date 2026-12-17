#include "../../TrainingQuest.h"

using namespace Sapphire;

// Questions and Lancers
class ClsLnc005 : public ScriptAPI::TrainingQuest
{
public:
  ClsLnc005() : TrainingQuest( 65974, 1000254, 1000254, 33, TurnIn::Talk, Offer::Combined )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( player.getClass() != Common::ClassJob::Lancer )
      return;

    const auto seq = quest.getSeq();
    if( seq == Seq1 && actorId == 1000756 )
      advance( quest, player, 1, Seq2, 1 );
    else if( seq == Seq2 && actorId == 2000963 )
      eventMgr().playQuestScene( player, getId(), 2, NONE );
    else if( seq == Seq3 && actorId == 1000756 )
      advance( quest, player, 14, Seq4 );
    else if( seq == Seq4 && actorId == 1000590 )
      advance( quest, player, 15, 5, 1 );
    else if( seq == 5 && actorId == 2000921 )
      eventMgr().playQuestScene( player, getId(), 16, NONE );
    else if( seq == 6 && actorId == 1000590 )
      advance( quest, player, 19, 7 );
    else if( seq == 7 && actorId == 1002815 )
      advance( quest, player, 20, 8 );
    else if( seq == 9 && actorId == 2000922 )
      ambush( quest, player, 26, 3781827 );
    else if( seq == 10 && actorId == 1002815 )
      advance( quest, player, 29, SeqFinish );
    else
      FieldQuest::onTalk( quest, player, actorId );
  }

  void onEventItem( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == Seq2 && actorId == 2000963 )
      ambush( quest, player, 3, 3783324 );
    else if( quest.getSeq() == 5 && actorId == 2000921 )
      advance( quest, player, 17, 6 );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( player.getClass() != Common::ClassJob::Lancer )
      return;
    if( quest.getSeq() == 8 && enemy.getBNpcNameId() == 17 )
    {
      quest.setUI8AL( quest.getUI8AL() + 1 );
      quest.setUI8BL( quest.getUI8AL() );
      if( quest.getUI8AL() >= 6 )
      {
        quest.setUI8AL( 0 );
        quest.setSeq( 9 );
      }
      return;
    }
    if( enemy.getTriggerOwnerId() != player.getId() )
      return;
    if( quest.getSeq() == Seq2 && enemy.getLayoutId() == 3783324 )
    {
      quest.setUI8AL( quest.getUI8AL() + 1 );
      if( quest.getUI8AL() < 5 )
        return;
      quest.setUI8AL( 0 );
      quest.setSeq( Seq3 );
    }
    else if( quest.getSeq() == 9 && enemy.getLayoutId() == 3781827 )
    {
      quest.setUI8BL( 0 );
      quest.setSeq( 10 );
    }
  }
};

EXPOSE_SCRIPT( ClsLnc005 );
