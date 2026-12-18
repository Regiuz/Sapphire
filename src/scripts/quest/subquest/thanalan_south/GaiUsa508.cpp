#include "quest/QuestRoute.h"

using namespace Sapphire;

// Blast from the Past
class GaiUsa508 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa508() : QuestRoute( 66296 )
  {
    step( 0, Trigger::Talk, 1004894, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BL, 1 );
    step( 1, Trigger::Kill, 2259 ).when( 1998 ).count( Counter::AL, 1 );
    step( 1, Trigger::Kill, 2260 ).when( 1999 ).count( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1004894, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa508 );
