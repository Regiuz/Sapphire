#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Shadowing the Summoner
class JobSmn400 : public ScriptAPI::ArrJobQuest
{
public:
  JobSmn400() : ArrJobQuest( 66629 )
  {
    step( 0, Trigger::Talk, 1006756, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006788, { dialogue( 2 ) } ).ambush( 1, { 4302608, 4302609, 4302610 } );
    step( SeqFinish, Trigger::Talk, 1006756, { rewards( 4 ), dialogue( 5 ) } );
  }
};

EXPOSE_SCRIPT( JobSmn400 );
