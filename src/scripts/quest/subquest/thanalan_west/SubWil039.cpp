#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ticked Off
class SubWil039 : public ScriptAPI::QuestRoute
{
public:
  SubWil039() : QuestRoute( 65767 )
  {
    step( 0, Trigger::Talk, 1002001, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002005, { dialogue( 1 ) } ).count( Counter::AH, 1 ).ambush( 1, { 4031174 } );
    step( 2, Trigger::Talk, 1002005, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1002001, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( SubWil039 );
