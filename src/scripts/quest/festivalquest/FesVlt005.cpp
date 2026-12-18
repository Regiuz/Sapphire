#include "quest/QuestRoute.h"

using namespace Sapphire;

// Never Say Farewell
class FesVlt005 : public ScriptAPI::QuestRoute
{
public:
  FesVlt005() : QuestRoute( 66837 )
  {
    step( 0, Trigger::Talk, 1005591, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1005591, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 6998, 1 }, { 6999, 1 } } );
  }
};

EXPOSE_SCRIPT( FesVlt005 );
