#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bringing Down the Mountain
class ClsExc300 : public ScriptAPI::QuestRoute
{
public:
  ClsExc300() : QuestRoute( 65855 )
  {
    step( 0, Trigger::Talk, 1000927, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1002115, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1002686, { dialogue( 3 ) } ).count( Counter::AL, 1, 1 );
    step( 2, Trigger::Talk, 1002713, { dialogue( 4 ) } ).count( Counter::BH, 1, 2 );
    step( 3, Trigger::Talk, 2000296, { dialogue( 5 ) } ).interact( 16 ).ambush( 1, { 3631814 } );
    step( 4, Trigger::Talk, 2000297, { dialogue( 7 ) } ).interact( 16 ).ambush( 1, { 3631816 } );
    step( 5, Trigger::Talk, 2000298, { dialogue( 9 ) } ).interact( 16 ).ambush( 1, { 3631818 } );
    step( 6, Trigger::Talk, 2000299, { dialogue( 11 ) } ).interact( 16 ).count( Counter::BH, 1 );
    step( 7, Trigger::Talk, 1002689, { prompt( 19 ) } ).challenge( 28 );
    step( SeqFinish, Trigger::Talk, 1000927, { rewards( 27 ) } );
  }
};

EXPOSE_SCRIPT( ClsExc300 );
