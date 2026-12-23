#include "quest/QuestRoute.h"

using namespace Sapphire;

// True U
class GaiUsc712 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc712() : QuestRoute( 66560 )
  {
    step( 0, Trigger::Talk, 1004917, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006609, { dialogue( 2 ) } ).count( Counter::AL, 4, 1 );
    step( 1, Trigger::Talk, 1006610, { dialogue( 4 ) } ).count( Counter::AL, 4, 2 );
    step( 1, Trigger::Talk, 1006611, { dialogue( 6 ) } ).count( Counter::AL, 4, 3 );
    step( 1, Trigger::Talk, 1006612, { dialogue( 8 ) } ).count( Counter::AL, 4, 4 );
    step( 2, Trigger::Talk, 1004917, { dialogue( 10 ) } );
    step( SeqFinish, Trigger::Talk, 1007483, { rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc712 );
