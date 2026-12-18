#include "quest/QuestRoute.h"

using namespace Sapphire;

// Winning Friends with Aldgoat
class ClsCul251 : public ScriptAPI::QuestRoute
{
public:
  ClsCul251() : QuestRoute( 65796 )
  {
    step( 0, Trigger::Talk, 1000947, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000956, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 4644, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsCul251 );
