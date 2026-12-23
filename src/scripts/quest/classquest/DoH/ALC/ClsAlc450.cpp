#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ultimate Alchemy
class ClsAlc450 : public ScriptAPI::QuestRoute
{
public:
  ClsAlc450() : QuestRoute( 66185 )
  {
    step( 0, Trigger::Talk, 1002299, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1002299, { prompt( 1 ), rewards( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 4607, 1, true }, { 4608, 1, true }, { 4606, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsAlc450 );
