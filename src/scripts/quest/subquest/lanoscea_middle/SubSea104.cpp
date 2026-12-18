#include "quest/QuestRoute.h"

using namespace Sapphire;

// Baiting Buzzards
class SubSea104 : public ScriptAPI::QuestRoute
{
public:
  SubSea104() : QuestRoute( 65937 )
  {
    step( 0, Trigger::Talk, 1003243, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::UseItem, 2001254 ).ambush( 1, { 3926278, 3926282 } ).give( Counter::BH, 2 );
    step( SeqFinish, Trigger::Talk, 1003243, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubSea104 );
