#include "quest/QuestRoute.h"

using namespace Sapphire;

// Shellfish Schemes
class BanSah302 : public ScriptAPI::QuestRoute
{
public:
  BanSah302() : QuestRoute( 66937 )
  {
    step( 0, Trigger::Talk, 1005940, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2837 ).when( 2532 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005940, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanSah302 );
