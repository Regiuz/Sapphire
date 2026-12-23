#include "quest/QuestRoute.h"

using namespace Sapphire;

// Alisaie's Resolve
class GaiUsd302 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd302() : QuestRoute( 66850 )
  {
    step( 0, Trigger::Talk, 1008540, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1007478, { dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd302 );
