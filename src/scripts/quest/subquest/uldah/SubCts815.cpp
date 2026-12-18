#include "quest/QuestRoute.h"

using namespace Sapphire;

// Gone to Pieces
class SubCts815 : public ScriptAPI::QuestRoute
{
public:
  SubCts815() : QuestRoute( 65688 )
  {
    step( 0, Trigger::Talk, 1001679, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1009295, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubCts815 );
