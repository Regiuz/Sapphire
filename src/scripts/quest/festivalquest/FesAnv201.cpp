#include "quest/QuestRoute.h"

using namespace Sapphire;

// 新生祭の役作り
class FesAnv201 : public ScriptAPI::QuestRoute
{
public:
  FesAnv201() : QuestRoute( 67865 )
  {
    step( 0, Trigger::Talk, 1017488, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1001353, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1000972, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1000100, { dialogue( 7 ) } );
    step( SeqFinish, Trigger::Talk, 1017488, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( FesAnv201 );
