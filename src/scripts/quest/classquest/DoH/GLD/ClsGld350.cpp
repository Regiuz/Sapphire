#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mammets on Fire
class ClsGld350 : public ScriptAPI::QuestRoute
{
public:
  ClsGld350() : QuestRoute( 66191 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1004093, { prompt( 1 ), rewards( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 2078, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsGld350 );
