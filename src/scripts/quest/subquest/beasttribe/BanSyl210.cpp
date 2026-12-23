#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fungal Foulness
class BanSyl210 : public ScriptAPI::QuestRoute
{
public:
  BanSyl210() : QuestRoute( 66812 )
  {
    step( 0, Trigger::Talk, 1005562, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2464 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005562, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl210 );
