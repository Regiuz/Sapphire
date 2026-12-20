#include "quest/QuestRoute.h"

using namespace Sapphire;

// Tea for Three
class GaiUsa509 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa509() : QuestRoute( 66297 )
  {
    step( 0, Trigger::Talk, 1006217, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CH, 3 );
    step( 1, Trigger::Talk, 1006702, { prompt( 2 ), dialogue( 3 ) } )
      .count( Counter::AH, 3 ).mark( Counter::AL ).spend( Counter::CH );
    step( 1, Trigger::Talk, 1006703, { prompt( 4 ), dialogue( 5 ) } )
      .count( Counter::AH, 3 ).mark( Counter::BH ).spend( Counter::CH );
    step( 1, Trigger::Talk, 1006704, { prompt( 6 ), dialogue( 7 ) } )
      .count( Counter::AH, 3 ).mark( Counter::BL ).spend( Counter::CH );
    step( SeqFinish, Trigger::Talk, 1006217, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa509 );
