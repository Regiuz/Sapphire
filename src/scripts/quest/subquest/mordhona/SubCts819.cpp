#include "quest/QuestRoute.h"

using namespace Sapphire;

// Simply to Dye For
class SubCts819 : public ScriptAPI::QuestRoute
{
public:
  SubCts819() : QuestRoute( 67094 )
  {
    step( 0, Trigger::Talk, 1006950, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006988, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubCts819 );
