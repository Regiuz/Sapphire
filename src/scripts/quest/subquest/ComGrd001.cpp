#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Pup No Longer (Twin Adder)
class ComGrd001 : public ScriptAPI::QuestRoute
{
public:
  ComGrd001() : QuestRoute( 66641 )
  {
    step( 0, Trigger::Talk, 1000168, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1005184, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), dialogue( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( ComGrd001 );
