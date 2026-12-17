#include "../../TrainingQuest.h"

using namespace Sapphire;

// A Dangerous Proposition
class ClsLnc003 : public ScriptAPI::TrainingQuest
{
public:
  ClsLnc003() : TrainingQuest( 65591, 1000254, 1000254, 11, TurnIn::Talk, Offer::Combined )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( player.getClass() != Common::ClassJob::Lancer )
      return;

    if( quest.getSeq() == Seq1 && actorId == 1001194 )
      advance( quest, player, 1, Seq2, 1 );
    else if( quest.getSeq() == Seq2 && actorId == 2000919 )
      eventMgr().playQuestScene( player, getId(), 3, NONE );
    else if( quest.getSeq() == Seq3 && actorId == 1001194 )
      advance( quest, player, 6, Seq4 );
    else if( quest.getSeq() == Seq4 && actorId == 2000920 )
      challenge( quest, player, 98, 7 );
    else
      FieldQuest::onTalk( quest, player, actorId );
  }

  void onEventItem( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == Seq2 && actorId == 2000919 )
      ambush( quest, player, 100, 3790598 );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == Seq2 && enemy.getTriggerOwnerId() == player.getId() && enemy.getLayoutId() == 3790598 )
    {
      quest.setUI8BH( 0 );
      quest.setSeq( Seq3 );
    }
  }
};

EXPOSE_SCRIPT( ClsLnc003 );
