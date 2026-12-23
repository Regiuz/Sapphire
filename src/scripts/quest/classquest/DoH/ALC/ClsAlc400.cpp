#include "quest/QuestRoute.h"

using namespace Sapphire;

// Might Made Right
class ClsAlc400 : public ScriptAPI::QuestRoute
{
public:
  ClsAlc400() : QuestRoute( 66184 )
  {
    step( 0, Trigger::Talk, 1002299, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1002299, { prompt( 1 ), rewards( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 4599, 3, true } } );
  }
};

EXPOSE_SCRIPT( ClsAlc400 );
