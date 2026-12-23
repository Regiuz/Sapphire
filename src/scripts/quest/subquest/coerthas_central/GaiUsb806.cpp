#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Fool and His Life Are Soon Parted
class GaiUsb806 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb806() : QuestRoute( 66451 )
  {
    step( 0, Trigger::Talk, 1006432, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2002151, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002151, { dialogue( 3 ) } ).ambush( 1, { 4293179 } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006432, { prompt( 4 ), rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb806 );
