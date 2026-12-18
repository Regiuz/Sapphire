#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Melding of the Minds
class ClsGld200 : public ScriptAPI::QuestRoute
{
public:
  ClsGld200() : QuestRoute( 66151 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1004093, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 2111, 1, false, true } } );
  }
};

EXPOSE_SCRIPT( ClsGld200 );
