#include "quest/QuestRoute.h"

using namespace Sapphire;

// Thank Heavensturn for You
class FesNyr005 : public ScriptAPI::QuestRoute
{
public:
  FesNyr005() : QuestRoute( 66832 )
  {
    step( 0, Trigger::Talk, 1005657, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005657, { dialogue( 3 ) } ).wear( 6966, 4 );
    step( 2, Trigger::Talk, 1005657, { dialogue( 6 ) } ).wear( 6965, 7 );
    step( 3, Trigger::Talk, 1005657, { dialogue( 9 ) } ).wear( 6967, 10 );
    step( 4, Trigger::Talk, 1000162, { dialogue( 12 ) } ).count( Counter::AL, 3, 1 ).wear( 6964, 13 );
    step( 4, Trigger::Talk, 1000786, { dialogue( 15 ) } ).count( Counter::AL, 3, 2 ).wear( 6964, 16 );
    step( 4, Trigger::Talk, 1000248, { dialogue( 18 ) } ).count( Counter::AL, 3, 3 ).wear( 6964, 19 );
    step( 5, Trigger::Talk, 1005664, { dialogue( 21 ) } ).wear( 6964, 22 );
    step( 6, Trigger::Talk, 1005657, { dialogue( 24 ) } ).wear( 6964, 25 );
    step( 7, Trigger::Talk, 1005707, { dialogue( 27, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).wear( 6964, 28 );
    step( SeqFinish, Trigger::Talk, 1005657, { rewards( 29 ) } );
  }
};

EXPOSE_SCRIPT( FesNyr005 );
