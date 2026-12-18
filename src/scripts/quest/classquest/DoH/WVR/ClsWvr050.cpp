#include "quest/QuestRoute.h"

using namespace Sapphire;

// Once More unto the Breeches
class ClsWvr050 : public ScriptAPI::QuestRoute
{
public:
  ClsWvr050() : QuestRoute( 66123 )
  {
    step( 0, Trigger::Talk, 1003818, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1003818, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 3274, 3 } } );
  }
};

EXPOSE_SCRIPT( ClsWvr050 );
