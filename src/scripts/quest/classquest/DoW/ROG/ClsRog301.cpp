#include "quest/QuestRoute.h"

using namespace Sapphire;

// Cloying Victory
class ClsRog301 : public ScriptAPI::QuestRoute
{
public:
  ClsRog301() : QuestRoute( 65691 )
  {
    step( 0, Trigger::Talk, 1009943, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2004863, { prompt( 3 ) } ).interact( 50 ).challenge( 95 );
    step( SeqFinish, Trigger::Talk, 1009943, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( ClsRog301 );
