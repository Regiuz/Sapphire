#include "quest/QuestRoute.h"

using namespace Sapphire;

// Days of Brandewine and Behemoths
class GaiUsc013 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc013() : QuestRoute( 66486 )
  {
    step( 0, Trigger::Talk, 1006484, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006485, { prompt( 2 ), dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1006484, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc013 );
