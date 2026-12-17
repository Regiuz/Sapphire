#include "../../TrainingQuest.h"

using namespace Sapphire;

// Eye of the Dragon
class JobDrg300 : public ScriptAPI::TrainingQuest
{
public:
  JobDrg300() : TrainingQuest( 66603, 1000254, 1006748, 19 )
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
    if( player.getClass() != Common::ClassJob::Lancer )
      return;

    if( quest.getSeq() == Seq1 && actorId == 1006748 )
      advance( quest, player, 2, Seq2 );
    else if( quest.getSeq() == Seq2 && actorId == 1007564 )
      advance( quest, player, 5, Seq3 );
    else if( quest.getSeq() == Seq3 && actorId == 1006375 )
      advance( quest, player, 8, Seq4 );
    else if( quest.getSeq() == Seq4 && actorId == 1007564 )
      advance( quest, player, 11, 5 );
    else if( quest.getSeq() == 5 && actorId == 2002420 )
    {
      if( quest.getUI8AL() >= 2 )
        advance( quest, player, 16, SeqFinish );
      else
        summon( quest, player, Matrons );
    }
    else
      FieldQuest::onTalk( quest, player, actorId );
  }

  void onWithinRange( World::Quest& quest, Entity::Player& player, uint32_t eventId, uint32_t range,
                      float x, float y, float z ) override
  {
    if( quest.getSeq() == 5 && range == 4307737 )
      summon( quest, player, Matrons );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    if( quest.getSeq() == 5 && credit( quest, player, enemy, Matrons ) )
      quest.setUI8AL( quest.getUI8AL() + 1 );
  }

private:
  static constexpr std::array< uint32_t, 2 > Matrons{ 4307738, 4307739 };
};

EXPOSE_SCRIPT( JobDrg300 );
