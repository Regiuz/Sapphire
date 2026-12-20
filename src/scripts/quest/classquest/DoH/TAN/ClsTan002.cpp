#include "quest/QuestRoute.h"

using namespace Sapphire;

// Geva's Gambit
class ClsTan002 : public ScriptAPI::QuestRoute
{
public:
  ClsTan002() : QuestRoute( 65671 )
  {
    step( 0, Trigger::Talk, 1000691, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000691, { prompt( 1 ), rewards( 100 ) } ).deliver( { { 5276, 12 } } );
  }
};

EXPOSE_SCRIPT( ClsTan002 );
