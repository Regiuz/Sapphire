#include "quest/QuestRoute.h"

using namespace Sapphire;

// Going the Extra Smile
class FesXms009 : public ScriptAPI::QuestRoute
{
public:
  FesXms009() : QuestRoute( 65890 )
  {
    step( 0, Trigger::Talk, 1010740, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1010747, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1010748, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1010740, { prompt( 8 ), dialogue( 9 ) } );
    step( 4, Trigger::Talk, 2005049, { dialogue( 11 ) } ).interact( 3 );
    step( 5, Trigger::Talk, 2005050, { dialogue( 14 ) } ).interact( 3 ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 2005051, { dialogue( 17 ) } ).interact( 3 ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 1010747, { dialogue( 19 ) } );
    step( SeqFinish, Trigger::Talk, 1010740, { prompt( 21 ), rewards( 26 ) } );
  }
};

EXPOSE_SCRIPT( FesXms009 );
