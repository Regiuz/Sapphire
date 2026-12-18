#include "quest/QuestRoute.h"

using namespace Sapphire;

// Practical Alchemy
class ClsAlc250 : public ScriptAPI::QuestRoute
{
public:
  ClsAlc250() : QuestRoute( 66119 )
  {
    step( 0, Trigger::Talk, 1002299, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1002299, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5522, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsAlc250 );
