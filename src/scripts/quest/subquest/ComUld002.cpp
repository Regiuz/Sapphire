#include "quest/QuestRoute.h"

using namespace Sapphire;

// Like Civilized Men and Women (Immortal Flames)
class ComUld002 : public ScriptAPI::QuestRoute
{
public:
  ComUld002() : QuestRoute( 67065 )
  {
    step( 0, Trigger::Talk, 1001634, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1009237, { dialogue( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( ComUld002 );
