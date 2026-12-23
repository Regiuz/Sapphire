#include "quest/QuestRoute.h"

using namespace Sapphire;

// For the Good of the Guild
class ClsArm451 : public ScriptAPI::QuestRoute
{
public:
  ClsArm451() : QuestRoute( 65819 )
  {
    step( 0, Trigger::Talk, 1001000, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001000, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 3861, 1, true }, { 2830, 1, true }, { 3868, 1, true } } );
    step( SeqFinish, Trigger::Talk, 1001001, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( ClsArm451 );
