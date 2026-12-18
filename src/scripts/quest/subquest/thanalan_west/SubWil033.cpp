#include "quest/QuestRoute.h"

using namespace Sapphire;

// So Close Yet So Far
class SubWil033 : public ScriptAPI::QuestRoute
{
public:
  SubWil033() : QuestRoute( 65761 )
  {
    step( 0, Trigger::Talk, 1002027, { prompt( 0 ) } ).give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 2001273 ).interact( 6 ).count( Counter::AH, 3, 1 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001274 ).interact( 6 ).count( Counter::AH, 3, 2 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001275 ).interact( 6 ).count( Counter::AH, 3, 3 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1002027, { prompt( 10 ), rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( SubWil033 );
