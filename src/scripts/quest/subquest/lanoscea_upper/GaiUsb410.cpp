#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Monster of Bronze Lake
class GaiUsb410 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb410() : QuestRoute( 66402 )
  {
    step( 0, Trigger::Talk, 1006332, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 139 ).when( 391 ).count( Counter::BH, 4 ).give( Counter::BH, 4 );
    step( 2, Trigger::Talk, 1006339, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 4 );
    step( 3, Trigger::UseItem, 1006339, { dialogue( 5 ) } ).give( Counter::BH, 2 );
    step( 4, Trigger::UseItem, 1006339, { dialogue( 7 ) } );
    step( 5, Trigger::Talk, 1006339, { dialogue( 8 ) } ).interact( 32 );
    step( 6, Trigger::Talk, 1006339, { dialogue( 11 ) } ).interact( 32 );
    step( SeqFinish, Trigger::Talk, 1006332, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb410 );
