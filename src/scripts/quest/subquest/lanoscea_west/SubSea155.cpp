#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mummy Dearest
class SubSea155 : public ScriptAPI::QuestRoute
{
public:
  SubSea155() : QuestRoute( 66682 )
  {
    step( 0, Trigger::Talk, 1003393, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1003450, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubSea155 );
