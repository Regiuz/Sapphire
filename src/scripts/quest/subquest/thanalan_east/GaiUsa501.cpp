#include "quest/QuestRoute.h"

using namespace Sapphire;

// Scholarly Funds
class GaiUsa501 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa501() : QuestRoute( 66289 )
  {
    step( 0, Trigger::Talk, 1006207, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006210, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa501 );
