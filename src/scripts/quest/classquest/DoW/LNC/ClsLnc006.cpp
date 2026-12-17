#include "../../TrainingQuest.h"

using namespace Sapphire;

// Proof of Might
class ClsLnc006 : public ScriptAPI::TrainingQuest
{
public:
  ClsLnc006() : TrainingQuest( 65975, 1000254, 1000254, 15 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( player.getClass() != Common::ClassJob::Lancer )
      return;

    if( quest.getSeq() == Seq1 && actorId == 2000924 )
      challenge( quest, player, 3, 9 );
    else if( quest.getSeq() == Seq2 && actorId == 1000448 )
      challenge( quest, player, 7, 10 );
    else
      FieldQuest::onTalk( quest, player, actorId );
  }
};

EXPOSE_SCRIPT( ClsLnc006 );
