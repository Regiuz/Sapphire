#include "quest/QuestRoute.h"

using namespace Sapphire;

// Brand Loyalty
class ClsTan008 : public ScriptAPI::QuestRoute
{
public:
  ClsTan008() : QuestRoute( 65600 )
  {
    step( 0, Trigger::Talk, 1000691, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000691, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 3639, 1, true } }, true );
    step( 2, Trigger::Talk, 1003674, { prompt( 4 ), dialogue( 5 ) } ).deliver( { { 3639, 1, true } } );
    step( SeqFinish, Trigger::Talk, 1000691, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( ClsTan008 );
