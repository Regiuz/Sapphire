#include "quest/QuestRoute.h"

using namespace Sapphire;

// Releasing a Burden
class ClsCul201 : public ScriptAPI::QuestRoute
{
public:
  ClsCul201() : QuestRoute( 65795 )
  {
    step( 0, Trigger::Talk, 1000947, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000956, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 4730, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsCul201 );
