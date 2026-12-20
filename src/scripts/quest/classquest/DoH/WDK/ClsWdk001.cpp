#include "quest/QuestRoute.h"

using namespace Sapphire;

// To Be the Wood
class ClsWdk001 : public ScriptAPI::QuestRoute
{
public:
  ClsWdk001() : QuestRoute( 65675 )
  {
    step( 0, Trigger::Talk, 1000153, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000153, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 2219, 3 } } );
  }
};

EXPOSE_SCRIPT( ClsWdk001 );
