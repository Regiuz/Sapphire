#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Crisis of Confidence
class ClsWdk005 : public ScriptAPI::QuestRoute
{
public:
  ClsWdk005() : QuestRoute( 65704 )
  {
    step( 0, Trigger::Talk, 1000153, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1000162, { dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000153, { prompt( 2 ), rewards( 100 ) } ).deliver( { { 5371, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsWdk005 );
