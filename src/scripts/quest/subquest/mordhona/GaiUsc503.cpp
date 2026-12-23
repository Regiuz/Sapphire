#include "quest/QuestRoute.h"

using namespace Sapphire;

// Playing the Postman
class GaiUsc503 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc503() : QuestRoute( 66527 )
  {
    step( 0, Trigger::Talk, 1006545, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CH, 1 ).give( Counter::CL, 1 ).give( Counter::DH, 1 );
    step( 1, Trigger::Talk, 1006546, { prompt( 2 ), dialogue( 3 ) } ).count( Counter::AL, 1 ).spend( Counter::CH );
    step( 1, Trigger::Talk, 1006547, { prompt( 5 ), dialogue( 6 ) } ).count( Counter::BH, 1 ).spend( Counter::CL );
    step( 1, Trigger::Talk, 1006548, { prompt( 8 ), dialogue( 9 ) } ).count( Counter::BL, 1 ).spend( Counter::DH );
    step( SeqFinish, Trigger::Talk, 1006545, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc503 );
