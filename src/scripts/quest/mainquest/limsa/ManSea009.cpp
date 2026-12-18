#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Mizzenmast Repast
class ManSea009 : public ScriptAPI::QuestRoute
{
public:
  ManSea009() : QuestRoute( 66081 )
  {
    step( 0, Trigger::Talk, 1000972, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001029, { dialogue( 2 ), dialogue( 3 ), dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .travel( 198, 4146949 )
      .wear( 3760, 5 );
    step( SeqFinish, Trigger::Talk, 1002694, { rewards( 7 ) } );
    step( SeqFinish, Trigger::Talk, 1001029, { prompt( 8 ) } ).travel( 198, 4146949, true );
  }
};

EXPOSE_SCRIPT( ManSea009 );
