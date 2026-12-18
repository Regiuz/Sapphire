#include "quest/QuestRoute.h"

using namespace Sapphire;

// All the Little Ladies (Limsa Lominsa)
class FesPdy002 : public ScriptAPI::QuestRoute
{
public:
  FesPdy002() : QuestRoute( 66839 )
  {
    step( 0, Trigger::Talk, 1005897, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1004093, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesPdy002 );
