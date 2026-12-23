#include "quest/QuestRoute.h"

using namespace Sapphire;

// Contents Unknown
class BanKob208 : public ScriptAPI::QuestRoute
{
public:
  BanKob208() : QuestRoute( 66878 )
  {
    step( 0, Trigger::Talk, 1005929, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003729 ).interact( 3 ).count( Counter::AH, 3, 1 ).ambush( 1, { 4627362, 4627363 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003730 ).interact( 3 ).count( Counter::AH, 3, 2 ).ambush( 3, { 4627365, 4627366 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003731 ).interact( 3 ).count( Counter::AH, 3, 3 ).ambush( 5, { 4627367, 4627368 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003732 ).interact( 3 ).count( Counter::AH, 3, 4 ).ambush( 7, { 4627369, 4627370 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003733 ).interact( 3 ).count( Counter::AH, 3, 5 ).ambush( 21, { 4627372, 4627374 } ).collect( Counter::DH ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1005929, { prompt( 19 ), rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( BanKob208 );
