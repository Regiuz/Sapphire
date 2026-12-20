#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Unending War
class GaiUsb604 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb604() : QuestRoute( 66422 )
  {
    step( 0, Trigger::Talk, 1006372, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006731, { dialogue( 4 ) } ).ambush( 1, { 4289901, 4289905 } ).guardedBy( 4289908 );
    step( 2, Trigger::Talk, 1006372, { dialogue( 7 ) } );
    step( 3, Trigger::Talk, 1006376, { dialogue( 8 ) } );
    step( SeqFinish, Trigger::Talk, 1006377, { rewards( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb604 );
