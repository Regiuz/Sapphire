#include "quest/QuestRoute.h"

using namespace Sapphire;

// Farmer of Fortune
class SubSea107 : public ScriptAPI::QuestRoute
{
public:
  SubSea107() : QuestRoute( 65940 )
  {
    step( 0, Trigger::Talk, 1003244, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001262 ).interact( 3 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1003244, { prompt( 3 ), rewards( 96 ) } );
  }
};

EXPOSE_SCRIPT( SubSea107 );
