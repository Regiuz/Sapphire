#include "quest/QuestRoute.h"

using namespace Sapphire;

// Eyes Unclouded
class GaiUse417 : public ScriptAPI::QuestRoute
{
public:
  GaiUse417() : QuestRoute( 65623 )
  {
    step( 0, Trigger::Talk, 1009976, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1008969, { dialogue( 2, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse417 );
