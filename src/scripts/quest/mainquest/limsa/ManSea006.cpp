#include "quest/QuestRoute.h"

using namespace Sapphire;

// Men of the Blue Tattoos
class ManSea006 : public ScriptAPI::QuestRoute
{
public:
  ManSea006() : QuestRoute( 66225 )
  {
    step( 0, Trigger::Talk, 1002237, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1000972, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( ManSea006 );
