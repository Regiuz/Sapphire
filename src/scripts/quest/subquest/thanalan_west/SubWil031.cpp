#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Dab'll Do Ya
class SubWil031 : public ScriptAPI::QuestRoute
{
public:
  SubWil031() : QuestRoute( 65759 )
  {
    step( 0, Trigger::Talk, 1002006, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 175 ).count( Counter::AL, 4 ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1002006, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubWil031 );
