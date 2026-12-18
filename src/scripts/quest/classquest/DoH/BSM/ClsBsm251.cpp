#include "quest/QuestRoute.h"

using namespace Sapphire;

// True as Steel
class ClsBsm251 : public ScriptAPI::QuestRoute
{
public:
  ClsBsm251() : QuestRoute( 65833 )
  {
    step( 0, Trigger::Talk, 1000997, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1001005, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5058, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsBsm251 );
