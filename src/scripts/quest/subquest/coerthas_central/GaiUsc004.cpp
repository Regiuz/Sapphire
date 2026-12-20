#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Heretic among Us
class GaiUsc004 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc004() : QuestRoute( 66477 )
  {
    step( 0, Trigger::Talk, 1006444, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006469, { prompt( 2 ) } ).challenge( 61 );
    step( 1, Trigger::Range, 4330074, { prompt( 9 ) } ).challenge( 61 );
    step( SeqFinish, Trigger::Talk, 1006467, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc004 );
