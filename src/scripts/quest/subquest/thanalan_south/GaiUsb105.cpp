#include "quest/QuestRoute.h"

using namespace Sapphire;

// Survey Says
class GaiUsb105 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb105() : QuestRoute( 66360 )
  {
    step( 0, Trigger::Talk, 1006288, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006290, { dialogue( 2 ) } ).count( Counter::AH, 3, 1 );
    step( 1, Trigger::Talk, 1006291, { dialogue( 3 ) } ).count( Counter::AH, 3, 2 );
    step( 1, Trigger::Talk, 1006292, { dialogue( 4 ) } ).count( Counter::AH, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1006288, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb105 );
