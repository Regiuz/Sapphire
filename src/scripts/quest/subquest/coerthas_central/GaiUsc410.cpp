#include "quest/QuestRoute.h"

using namespace Sapphire;

// Doubt Truth to Be a Liar
class GaiUsc410 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc410() : QuestRoute( 66521 )
  {
    step( 0, Trigger::Talk, 1006538, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002540, { dialogue( 3 ) } ).interact( 1 ).ambush( 1, { 4301829, 4301830 } ).count( Counter::AH, 3, 1 );
    step( 1, Trigger::Talk, 1006540, { dialogue( 4 ) } ).withoutProgress();
    step( 1, Trigger::Emote, 1006540, { dialogue( 5 ) } ).when( 12 ).count( Counter::AH, 3, 2 );
    step( 1, Trigger::Talk, 2002541, { dialogue( 8 ) } ).interact( 1 ).ambush( 3, { 4301839, 4301840, 4301841 } ).count( Counter::AH, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1006518, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc410 );
