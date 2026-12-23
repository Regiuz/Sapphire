#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Insulted Intelligence
class JobMnk350 : public ScriptAPI::ArrJobQuest
{
public:
  JobMnk350() : ArrJobQuest( 66598 )
  {
    step( 0, Trigger::Talk, 1006749, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::UseItem, 2002441, { dialogue( 3 ) } ).ambush( 1, { 4308179, 4308190, 4308191, 4308192 } );
    step( 2, Trigger::Talk, 2002442, { dialogue( 4 ) } ).interact( 14 ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1006749, { prompt( 6 ), rewards( 7 ), dialogue( 8 ) } );
  }
};

EXPOSE_SCRIPT( JobMnk350 );
