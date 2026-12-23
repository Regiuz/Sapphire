#include "quest/QuestRoute.h"

using namespace Sapphire;

// You Can't Take It with You
class GaiUsb503 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb503() : QuestRoute( 66408 )
  {
    step( 0, Trigger::Talk, 1006672, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006357, { dialogue( 2 ) } ).count( Counter::AL, 1, 1 ).mark( Counter::BL ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1001679, { dialogue( 3 ) } ).count( Counter::BH, 1, 2 ).mark( Counter::CH ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1006672, { prompt( 4 ), dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::CH, 1 );
    step( SeqFinish, Trigger::Talk, 1003958, { prompt( 6 ), rewards( 7 ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    // Older saves put the repaired horologe (ITEM2) in AH. Send CH before Eluned opens the trade.
    if( actorId == 1003958 && quest.getSeq() == SeqFinish && !quest.getUI8CH() )
    {
      quest.setUI8AH( 0 );
      quest.setUI8CH( 1 );
      player.updateQuest( quest );
    }
    QuestRoute::onTalk( quest, player, actorId );
  }
};

EXPOSE_SCRIPT( GaiUsb503 );
