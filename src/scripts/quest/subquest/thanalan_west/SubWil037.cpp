#include "quest/QuestRoute.h"

using namespace Sapphire;

// Tackle the Problem
class SubWil037 : public ScriptAPI::QuestRoute
{
public:
  SubWil037() : QuestRoute( 65765 )
  {
    step( 0, Trigger::Talk, 1002044, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 769 ).count( Counter::AL, 2 ).give( Counter::BH, 2 );
    step( SeqFinish, Trigger::Talk, 1002044, { prompt( 1 ), rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubWil037 );
