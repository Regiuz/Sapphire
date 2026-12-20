#include "quest/QuestRoute.h"

using namespace Sapphire;

// Aldgoat Everything
class ClsTan004 : public ScriptAPI::QuestRoute
{
public:
  ClsTan004() : QuestRoute( 65673 )
  {
    step( 0, Trigger::Talk, 1000691, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000691, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 3784, 1, false, true } } );
  }
};

EXPOSE_SCRIPT( ClsTan004 );
