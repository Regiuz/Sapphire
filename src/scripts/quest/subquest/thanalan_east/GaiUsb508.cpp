#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Warden Works in Mysterious Ways
class GaiUsb508 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb508() : QuestRoute( 66413 )
  {
    step( 0, Trigger::Talk, 1003958, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002103, { dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 46 );
    step( SeqFinish, Trigger::Talk, 1003958, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb508 );
