#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Scent of a Mongrel
class SubWil092 : public ScriptAPI::QuestRoute
{
public:
  SubWil092() : QuestRoute( 65877 )
  {
    step( 0, Trigger::Talk, 1002064, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 138 ).when( 302 ).count( Counter::BH, 4 ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1003814, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubWil092 );
