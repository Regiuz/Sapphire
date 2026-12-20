#include "quest/QuestRoute.h"

using namespace Sapphire;

// My First Chaser Hammer
class ClsGld021 : public ScriptAPI::QuestRoute
{
public:
  ClsGld021() : QuestRoute( 66146 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1004093, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5062, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsGld021 );
