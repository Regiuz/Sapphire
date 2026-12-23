#include "quest/QuestRoute.h"

using namespace Sapphire;

// With One Stone
class BanSyl201 : public ScriptAPI::QuestRoute
{
public:
  BanSyl201() : QuestRoute( 66803 )
  {
    step( 0, Trigger::Talk, 1005562, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 403 ).when( 567 ).count( Counter::BH, 2 );
    step( 1, Trigger::Kill, 764 ).when( 69 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005562, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl201 );
