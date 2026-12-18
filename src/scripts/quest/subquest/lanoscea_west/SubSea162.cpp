#include "quest/QuestRoute.h"

using namespace Sapphire;

// Toxic Avenger
class SubSea162 : public ScriptAPI::QuestRoute
{
public:
  SubSea162() : QuestRoute( 66684 )
  {
    step( 0, Trigger::Talk, 1003450, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 181 ).when( 1181 ).count( Counter::BH, 3 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1003450, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubSea162 );
