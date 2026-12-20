#include "quest/classquest/JobUnlockQuest.h"

using namespace Sapphire;

// Brother from Another Mother
class JobMnk300 : public ScriptAPI::JobUnlockQuest
{
public:
  JobMnk300() : JobUnlockQuest( 66597 )
  {
    step( 0, Trigger::Talk, 1001286, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006749, { dialogue( 2 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::UseItem, 2002439, { dialogue( 4 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 2002440, { prompt( 5 ) } ).interact( 1 ).challenge( 70 );
    step( SeqFinish, Trigger::Talk, 1006749, { prompt( 8 ), rewards( 9 ), jobStone( 10 ) } );
  }
};

EXPOSE_SCRIPT( JobMnk300 );
