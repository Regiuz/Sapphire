#include "quest/QuestRoute.h"

using namespace Sapphire;

// Never Forget
class GaiUsa301 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa301() : QuestRoute( 66269 )
  {
    // The parcel stays in the journal through the egg exchange.
    step( 0, Trigger::Talk, 1000590, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1003272, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1001208, { prompt( 3 ), dialogue( 4 ) } ).deliver( { { 4772, 1 } } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1007721, { dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1007721, { dialogue( 7 ) } ).withoutProgress();
    step( 4, Trigger::Talk, 1003393, { dialogue( 6 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006193, { prompt( 8 ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa301 );
