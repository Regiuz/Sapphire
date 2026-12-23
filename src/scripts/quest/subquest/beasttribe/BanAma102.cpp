#include "quest/QuestRoute.h"

using namespace Sapphire;

// Borderline Slaughter
class BanAma102 : public ScriptAPI::QuestRoute
{
public:
  BanAma102() : QuestRoute( 66759 )
  {
    step( 0, Trigger::Talk, 1005550, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 739 ).when( 245 ).count( Counter::BH, 2 );
    step( 1, Trigger::Kill, 742 ).when( 258 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005550, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanAma102 );
