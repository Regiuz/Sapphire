#include "quest/QuestRoute.h"

using namespace Sapphire;

// Clutch and Kin
class BanSah002 : public ScriptAPI::QuestRoute
{
public:
  BanSah002() : QuestRoute( 66911 )
  {
    step( 0, Trigger::Talk, 1005937, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1005940, { dialogue( 3 ) } );
    step( 2, Trigger::Range, 4635613, { dialogue( 5 ) } ).ambush( 1, { 4635610, 4635611, 4635612 } );
    step( 3, Trigger::Talk, 1008897, { dialogue( 18, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 35 );
    step( SeqFinish, Trigger::Talk, 1005937, { dialogue( 21, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), rewards( 22 ) } );
  }
};

EXPOSE_SCRIPT( BanSah002 );
