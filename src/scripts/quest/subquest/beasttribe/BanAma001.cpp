#include "quest/QuestRoute.h"

using namespace Sapphire;

// Peace for Thanalan
class BanAma001 : public ScriptAPI::QuestRoute
{
public:
  BanAma001() : QuestRoute( 66753 )
  {
    step( 0, Trigger::Talk, 1004576, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006217, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2002919, { dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 12 );
    step( SeqFinish, Trigger::Talk, 1005553, { rewards( 11, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( BanAma001 );
