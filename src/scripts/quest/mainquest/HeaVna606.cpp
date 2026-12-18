#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Great New Nation
class HeaVna606 : public ScriptAPI::QuestRoute
{
public:
  HeaVna606() : QuestRoute( 67191 )
  {
    step( 0, Trigger::Talk, 1012406, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Territory, 399, { dialogue( 3, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 2, Trigger::Territory, 478, { dialogue( 5, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012097, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna606 );
