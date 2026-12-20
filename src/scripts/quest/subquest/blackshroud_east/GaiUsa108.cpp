#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Porcine Plight
class GaiUsa108 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa108() : QuestRoute( 66258 )
  {
    step( 0, Trigger::Talk, 1000563, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2001920, { dialogue( 3 ) } ).interact( 1 ).ambush( 1, { 4278237, 4278233 } ).countDefeats( Counter::AL, 1 );
    step( 1, Trigger::Talk, 2001921, { dialogue( 5 ) } ).interact( 1 ).ambush( 3, { 4278251 } ).count( Counter::BH, 1, 2 );
    step( SeqFinish, Trigger::Talk, 1000563, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa108 );
