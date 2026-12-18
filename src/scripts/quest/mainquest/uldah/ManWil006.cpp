#include "quest/QuestRoute.h"

using namespace Sapphire;

// Secrets and Lies
class ManWil006 : public ScriptAPI::QuestRoute
{
public:
  ManWil006() : QuestRoute( 66164 )
  {
    step( 0, Trigger::Talk, 1002058, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1001353, { prompt( 1 ), rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( ManWil006 );
