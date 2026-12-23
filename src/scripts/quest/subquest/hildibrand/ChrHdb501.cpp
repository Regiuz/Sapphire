#include "quest/QuestRoute.h"

using namespace Sapphire;

// Shades of Sil'dih
class ChrHdb501 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb501() : QuestRoute( 66026 )
  {
    step( 0, Trigger::Talk, 1010708, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1001285, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1011620, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1011672, { dialogue( 8 ) } );
    step( SeqFinish, Trigger::Talk, 1011677, { rewards( 14, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb501 );
