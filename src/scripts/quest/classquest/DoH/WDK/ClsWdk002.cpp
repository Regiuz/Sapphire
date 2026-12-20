#include "quest/QuestRoute.h"

using namespace Sapphire;

// Supplies for the Sick
class ClsWdk002 : public ScriptAPI::QuestRoute
{
public:
  ClsWdk002() : QuestRoute( 65676 )
  {
    step( 0, Trigger::Talk, 1000153, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000153, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5364, 12 } } );
  }
};

EXPOSE_SCRIPT( ClsWdk002 );
