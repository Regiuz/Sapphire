#include "quest/QuestRoute.h"

using namespace Sapphire;

// Streets of Moonfire (Gridania)
class FesSum001 : public ScriptAPI::QuestRoute
{
public:
  FesSum001() : QuestRoute( 67070 )
  {
    step( 0, Trigger::Talk, 1009243, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1009242, { rewards( 3 ) } ).wear( 2970, 4, 2967 );
  }
};

EXPOSE_SCRIPT( FesSum001 );
