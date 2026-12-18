#include "quest/QuestRoute.h"

using namespace Sapphire;

// Showing Your Steel
class ClsArm251 : public ScriptAPI::QuestRoute
{
public:
  ClsArm251() : QuestRoute( 65815 )
  {
    step( 0, Trigger::Talk, 1001000, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1001001, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5058, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsArm251 );
