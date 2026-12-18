#include "quest/QuestRoute.h"

using namespace Sapphire;

// Help Me, Lord of the Dance
class SubWil159 : public ScriptAPI::QuestRoute
{
public:
  SubWil159() : QuestRoute( 66963 )
  {
    step( 0, Trigger::Talk, 1007799, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007800, { dialogue( 2 ) } ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 1001697, { dialogue( 4 ) } ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 1007801, { dialogue( 6 ) } ).count( Counter::AL, 3, 3 );
    step( 2, Trigger::Talk, 1007798, { dialogue( 9 ) } );
    step( SeqFinish, Trigger::Emote, 1007798, { rewards( 14 ) } ).when( 11 );
  }
};

EXPOSE_SCRIPT( SubWil159 );
