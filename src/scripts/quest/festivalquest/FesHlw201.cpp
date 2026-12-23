#include "quest/QuestRoute.h"

using namespace Sapphire;

// Investigating the Inimical
class FesHlw201 : public ScriptAPI::QuestRoute
{
public:
  FesHlw201() : QuestRoute( 67685 )
  {
    step( 0, Trigger::Talk, 1015778, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1015779, { dialogue( 5 ) } ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 1015780, { dialogue( 7 ) } ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 1015781, { dialogue( 9 ) } ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1015778, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw201 );
