#include "../../TrainingQuest.h"

using namespace Sapphire;

// A Song of Bards and Bowmen
class JobBrd300 : public ScriptAPI::TrainingQuest
{
public:
  JobBrd300() : TrainingQuest( 66621, 1000200, 1006750, 10, TurnIn::Trade )
  {
  }

  void reward( Entity::Player& player, uint32_t choice ) override
  {
    FieldQuest::reward( player, choice );
    if( player.isQuestCompleted( getId() ) )
      player.addGearSet();
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( player.getClass() != Common::ClassJob::Archer )
      return;

    if( quest.getSeq() == Seq1 && actorId == 1006750 )
      advance( quest, player, 2, Seq2 );
    else if( quest.getSeq() == Seq2 && actorId == 1007834 )
      advance( quest, player, 3, Seq3 );
    else if( quest.getSeq() == Seq3 && actorId == 2002364 )
      advance( quest, player, 4, Seq4, 1 );
    else if( quest.getSeq() == Seq4 && actorId == 1007834 )
      advance( quest, player, 7, SeqFinish, 1, true );
    else
      FieldQuest::onTalk( quest, player, actorId );
  }
};

EXPOSE_SCRIPT( JobBrd300 );
