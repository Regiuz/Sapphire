#include "quest/QuestRoute.h"

using namespace Sapphire;

// Lichyard Lilies
class SubWil118 : public ScriptAPI::QuestRoute
{
public:
  SubWil118() : QuestRoute( 66163 )
  {
    step( 0, Trigger::Talk, 1003936, { prompt( 0 ) } ).give( Counter::DH, 5 );
    step( 1, Trigger::UseItem, 2001413 ).count( Counter::AH, 5, 1 ).give( Counter::BH, 5 );
    step( 1, Trigger::UseItem, 2001414 ).count( Counter::AH, 5, 2 ).give( Counter::BH, 5 );
    step( 1, Trigger::UseItem, 2001415 ).count( Counter::AH, 5, 3 ).give( Counter::BH, 5 );
    step( 1, Trigger::UseItem, 2001416 ).count( Counter::AH, 5, 4 ).give( Counter::BH, 5 );
    step( 1, Trigger::UseItem, 2001417 ).count( Counter::AH, 5, 5 ).give( Counter::BH, 5 );
    step( SeqFinish, Trigger::Talk, 1003936, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( SubWil118 );
