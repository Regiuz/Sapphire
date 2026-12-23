#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fragments of Truth
class GaiUsd501 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd501() : QuestRoute( 65579 )
  {
    step( 0, Trigger::Talk, 1007478, { prompt( 0 ), dialogue( 1 ), dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1009769, { dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1009770, { dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 39 );
    step( 3, Trigger::Talk, 1009771, { dialogue( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 4, Trigger::Talk, 1009772, { dialogue( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1009768, { rewards( 14 ) } );
  }

  void completed( Entity::Player& player ) override
  {
    player.getDutyProgress().unlock( player, 30016 );
  }
};

EXPOSE_SCRIPT( GaiUsd501 );
