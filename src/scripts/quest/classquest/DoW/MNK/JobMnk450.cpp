#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// The Pursuit of Power
class JobMnk450 : public ScriptAPI::ArrJobQuest
{
public:
  JobMnk450() : ArrJobQuest( 66600 )
  {
    step( 0, Trigger::Talk, 1006749, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::UseItem, 2002445, { dialogue( 3 ) } )
      .ambush( 1, { 4308359, 4308360, 4308361, 4308362, 4308363, 4308364, 4308365 } );
    step( 2, Trigger::Talk, 2002446, { dialogue( 4 ) } ).interact( 1 ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1006749, { prompt( 6 ), rewards( 7 ), dialogue( 8 ) } );
  }
};

EXPOSE_SCRIPT( JobMnk450 );
