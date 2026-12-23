#include "quest/QuestRoute.h"

using namespace Sapphire;

// Crazy about Crystals
class GaiUsc413 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc413() : QuestRoute( 66524 )
  {
    step( 0, Trigger::Talk, 1006543, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002206, { dialogue( 3 ) } ).interact( 1 ).ambush( 3, { 4302140, 4302141 } ).count( Counter::AH, 2, 1 );
    step( 1, Trigger::Talk, 2002207, { dialogue( 5 ) } ).interact( 1 ).ambush( 5, { 4302152, 4302153, 4302154 } ).count( Counter::AH, 2, 2 );
    step( SeqFinish, Trigger::Talk, 1006543, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc413 );
