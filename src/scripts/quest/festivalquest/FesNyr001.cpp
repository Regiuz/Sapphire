#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Horse for Heavensturn
class FesNyr001 : public ScriptAPI::QuestRoute
{
public:
  FesNyr001() : QuestRoute( 66828 )
  {
    step( 0, Trigger::Talk, 1005706, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1005657, { rewards( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( FesNyr001 );
