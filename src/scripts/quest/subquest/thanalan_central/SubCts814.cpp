#include "quest/QuestRoute.h"

using namespace Sapphire;

// Marvelously Mutable Materia
class SubCts814 : public ScriptAPI::QuestRoute
{
public:
  SubCts814() : QuestRoute( 66999 )
  {
    step( 0, Trigger::Talk, 1001428, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1001425, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubCts814 );
