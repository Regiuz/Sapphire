#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sometimes the Old Ways Are Best
class SubWil072 : public ScriptAPI::QuestRoute
{
public:
  SubWil072() : QuestRoute( 65862 )
  {
    step( 0, Trigger::Talk, 1001439, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 431 ).count( Counter::AL, 8 ).give( Counter::BH, 8 );
    step( SeqFinish, Trigger::Talk, 1001436, { prompt( 1 ), rewards( 100 ) } );
  }
};

EXPOSE_SCRIPT( SubWil072 );
