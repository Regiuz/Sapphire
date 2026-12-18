#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Pound of Cure
class SubSea062 : public ScriptAPI::QuestRoute
{
public:
  SubSea062() : QuestRoute( 66010 )
  {
    step( 0, Trigger::Talk, 1002634, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1002632, { prompt( 1 ), rewards( 100 ) } ).deliver( { { 4552, 1 } } );
  }
};

EXPOSE_SCRIPT( SubSea062 );
