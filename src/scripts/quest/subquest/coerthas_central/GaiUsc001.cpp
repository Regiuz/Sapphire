#include "quest/QuestRoute.h"

using namespace Sapphire;

// Influencing Inquisitors
class GaiUsc001 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc001() : QuestRoute( 66474 )
  {
    step( 0, Trigger::Talk, 1006461, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006466, { dialogue( 2 ) } ).count( Counter::AH, 4, 1 ).mark( Counter::CH );
    step( 1, Trigger::Talk, 1006441, { dialogue( 3 ) } ).count( Counter::AH, 4, 2 ).mark( Counter::AL );
    step( 1, Trigger::Talk, 1006448, { dialogue( 4 ) } ).count( Counter::AH, 4, 3 ).mark( Counter::BH );
    step( 1, Trigger::Talk, 1007585, { dialogue( 5 ) } ).count( Counter::AH, 4, 4 ).mark( Counter::BL );
    step( SeqFinish, Trigger::Talk, 1006467, { rewards( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc001 );
