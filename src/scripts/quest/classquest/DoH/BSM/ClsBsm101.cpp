#include "quest/QuestRoute.h"

using namespace Sapphire;

// Riveting Ramblings
class ClsBsm101 : public ScriptAPI::QuestRoute
{
public:
  ClsBsm101() : QuestRoute( 65830 )
  {
    step( 0, Trigger::Talk, 1000997, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000997, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5091, 12 } } );
  }
};

EXPOSE_SCRIPT( ClsBsm101 );
