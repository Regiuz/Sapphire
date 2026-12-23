#include "quest/QuestRoute.h"

using namespace Sapphire;

// Like Civilized Men and Women (Twin Adder)
class ComGrd002 : public ScriptAPI::QuestRoute
{
public:
  ComGrd002() : QuestRoute( 67063 )
  {
    step( 0, Trigger::Talk, 1009294, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1009235, { dialogue( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( ComGrd002 );
