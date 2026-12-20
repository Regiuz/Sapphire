#include "quest/QuestRoute.h"

using namespace Sapphire;

// My First Head Knife
class ClsTan100 : public ScriptAPI::QuestRoute
{
public:
  ClsTan100() : QuestRoute( 65745 )
  {
    step( 0, Trigger::Talk, 1000691, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000691, { prompt( 1 ), rewards( 100 ) } ).deliver( { { 5275, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsTan100 );
