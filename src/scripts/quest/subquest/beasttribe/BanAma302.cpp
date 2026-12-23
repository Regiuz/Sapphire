#include "quest/QuestRoute.h"

using namespace Sapphire;

// Unholier than Thou
class BanAma302 : public ScriptAPI::QuestRoute
{
public:
  BanAma302() : QuestRoute( 66779 )
  {
    step( 0, Trigger::Talk, 1005552, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 742 ).when( 1840 ).count( Counter::BH, 3 );
    step( 1, Trigger::Kill, 740 ).when( 1839 ).count( Counter::BL, 3 );
    step( SeqFinish, Trigger::Talk, 1005552, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanAma302 );
