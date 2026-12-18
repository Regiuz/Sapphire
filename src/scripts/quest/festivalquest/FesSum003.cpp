#include "quest/QuestRoute.h"

using namespace Sapphire;

// Streets of Moonfire (Ul'dah)
class FesSum003 : public ScriptAPI::QuestRoute
{
public:
  FesSum003() : QuestRoute( 67072 )
  {
    step( 0, Trigger::Talk, 1009244, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1009242, { rewards( 3 ) } ).wear( 2970, 4, 2967 );
  }
};

EXPOSE_SCRIPT( FesSum003 );
