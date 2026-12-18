#include "quest/QuestRoute.h"

using namespace Sapphire;

// By the Sweat of Your Brow
class ClsBsm201 : public ScriptAPI::QuestRoute
{
public:
  ClsBsm201() : QuestRoute( 65832 )
  {
    step( 0, Trigger::Talk, 1000997, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000997, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 2344, 1, false, true } } );
  }
};

EXPOSE_SCRIPT( ClsBsm201 );
