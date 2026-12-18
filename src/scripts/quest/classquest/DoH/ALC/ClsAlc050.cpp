#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Second Principle
class ClsAlc050 : public ScriptAPI::QuestRoute
{
public:
  ClsAlc050() : QuestRoute( 66114 )
  {
    step( 0, Trigger::Talk, 1002299, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1002299, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 4564, 3 } } );
  }
};

EXPOSE_SCRIPT( ClsAlc050 );
