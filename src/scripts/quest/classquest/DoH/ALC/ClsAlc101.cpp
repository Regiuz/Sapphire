#include "quest/QuestRoute.h"

using namespace Sapphire;

// All of Your Beeswax
class ClsAlc101 : public ScriptAPI::QuestRoute
{
public:
  ClsAlc101() : QuestRoute( 66116 )
  {
    step( 0, Trigger::Talk, 1002299, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1002299, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5515, 12 } } );
  }
};

EXPOSE_SCRIPT( ClsAlc101 );
