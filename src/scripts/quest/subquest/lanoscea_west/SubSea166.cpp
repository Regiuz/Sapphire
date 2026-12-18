#include "quest/QuestRoute.h"

using namespace Sapphire;

// I Hereby Relieve You
class SubSea166 : public ScriptAPI::QuestRoute
{
public:
  SubSea166() : QuestRoute( 66688 )
  {
    step( 0, Trigger::Talk, 1006614, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1007638, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubSea166 );
