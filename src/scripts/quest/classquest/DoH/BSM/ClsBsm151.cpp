#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Business of Blacksmithing
class ClsBsm151 : public ScriptAPI::QuestRoute
{
public:
  ClsBsm151() : QuestRoute( 65831 )
  {
    step( 0, Trigger::Talk, 1000997, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001005, { dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1001005, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 1605, 1 }, { 1753, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsBsm151 );
