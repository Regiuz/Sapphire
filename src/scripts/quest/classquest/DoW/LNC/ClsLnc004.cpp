#include "../../TrainingQuest.h"

using namespace Sapphire;

// Lance of Destiny
class ClsLnc004 : public ScriptAPI::TrainingQuest
{
public:
  ClsLnc004() : TrainingQuest( 65592, 1000254, 1000254, 14, TurnIn::Talk, Offer::Combined )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( player.getClass() != Common::ClassJob::Lancer )
      return;

    if( quest.getSeq() == Seq1 && actorId == 2000977 )
      challenge( quest, player, 3, 8 );
    else if( quest.getSeq() == Seq2 && actorId == 1000254 )
      advance( quest, player, 5, Seq3 );
    else if( quest.getSeq() == Seq4 && actorId == 2000089 )
      advance( quest, player, 6, 5, 0, true );
    else if( quest.getSeq() == 5 && actorId == 2000978 )
      challenge( quest, player, 10, 55 );
    else
      FieldQuest::onTalk( quest, player, actorId );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& enemy, Entity::Player& player ) override
  {
    // The kill listener uses BNpcBase 15. East Shroud wild boars have BNpcName 16.
    constexpr uint32_t WildBoar = 15;
    if( quest.getSeq() != Seq3 || enemy.getBNpcBaseId() != WildBoar || player.getClass() != Common::ClassJob::Lancer )
      return;

    quest.setUI8BH( quest.getUI8BH() + 1 );
    eventMgr().sendEventNotice( player, getId(), 2, 2, quest.getUI8BH(), 10 );
    if( quest.getUI8BH() >= 10 )
      quest.setSeq( Seq4 );
  }
};

EXPOSE_SCRIPT( ClsLnc004 );
