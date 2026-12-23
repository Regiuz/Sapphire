#include "quest/QuestRoute.h"

using namespace Sapphire;

// It Was a Very Good Year
class GaiUsb309 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb309() : QuestRoute( 66386 )
  {
    step( 0, Trigger::Talk, 1006305, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006312, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 2002062, { dialogue( 5 ) } ).interact( 11 ).ambush( 1, { 4293297 } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1006305, { prompt( 6 ), dialogue( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006266, { prompt( 8 ), rewards( 9 ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    // Older saves reached Wheiskaet without the Bacchus wine in the quest item slot.
    if( actorId == 1006266 && quest.getSeq() == SeqFinish && !quest.getUI8BH() )
      quest.setUI8BH( 1 );
    QuestRoute::onTalk( quest, player, actorId );
  }
};

EXPOSE_SCRIPT( GaiUsb309 );
