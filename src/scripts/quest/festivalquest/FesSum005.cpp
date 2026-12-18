#include "quest/QuestRoute.h"

using namespace Sapphire;

// Blast It! Moonfire Faire
class FesSum005 : public ScriptAPI::QuestRoute
{
public:
  FesSum005() : QuestRoute( 67074 )
  {
    step( 0, Trigger::Talk, 1009242, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1009249, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesSum005 );
