#include "quest/QuestRoute.h"

using namespace Sapphire;

// Explode It! Moonfire Faire
class FesSum006 : public ScriptAPI::QuestRoute
{
public:
  FesSum006() : QuestRoute( 67075 )
  {
    step( 0, Trigger::Talk, 1009242, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1009250, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesSum006 );
