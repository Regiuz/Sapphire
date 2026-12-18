#include "quest/QuestRoute.h"

using namespace Sapphire;

// Streets of Moonfire (Limsa Lominsa)
class FesSum002 : public ScriptAPI::QuestRoute
{
public:
  FesSum002() : QuestRoute( 67071 )
  {
    step( 0, Trigger::Talk, 1009470, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1009242, { rewards( 3 ) } ).wear( 2970, 4, 2967 );
  }
};

EXPOSE_SCRIPT( FesSum002 );
