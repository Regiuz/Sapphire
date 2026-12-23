#include "quest/QuestRoute.h"

using namespace Sapphire;

// Rubble Rouser
class GaiUsb908 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb908() : QuestRoute( 66467 )
  {
    step( 0, Trigger::Talk, 1006456, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002159 ).interact( 3 ).count( Counter::AH, 5, 1 );
    step( 1, Trigger::Talk, 2002160 ).interact( 1 ).count( Counter::AH, 5, 2 );
    step( 1, Trigger::Talk, 2002161 ).interact( 1 ).count( Counter::AH, 5, 3 );
    step( 1, Trigger::Talk, 2002162 ).interact( 1 ).count( Counter::AH, 5, 4 );
    step( 1, Trigger::Talk, 2002163 ).interact( 1 ).count( Counter::AH, 5, 5 );
    step( SeqFinish, Trigger::Talk, 1006456, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb908 );
