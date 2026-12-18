#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bloodied and Bowed
class SubWil074 : public ScriptAPI::QuestRoute
{
public:
  SubWil074() : QuestRoute( 65924 )
  {
    step( 0, Trigger::Talk, 1001434, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1001445, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 4552, 1 } } );
  }
};

EXPOSE_SCRIPT( SubWil074 );
