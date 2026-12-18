#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Arcanist's Tome
class ClsAlc200 : public ScriptAPI::QuestRoute
{
public:
  ClsAlc200() : QuestRoute( 66118 )
  {
    step( 0, Trigger::Talk, 1002299, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1002299, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 2149, 1, false, true } } );
  }
};

EXPOSE_SCRIPT( ClsAlc200 );
