#include "quest/QuestRoute.h"

using namespace Sapphire;

// Pans of Steel
class ClsArm351 : public ScriptAPI::QuestRoute
{
public:
  ClsArm351() : QuestRoute( 65817 )
  {
    step( 0, Trigger::Talk, 1001000, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001000, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 2502, 1, true } }, true );
    step( SeqFinish, Trigger::Talk, 1000947, { prompt( 4 ), rewards( 5 ) } ).deliver( { { 2502, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsArm351 );
