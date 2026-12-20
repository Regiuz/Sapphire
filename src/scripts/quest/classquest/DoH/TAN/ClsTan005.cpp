#include "quest/QuestRoute.h"

using namespace Sapphire;

// Skin in the Game
class ClsTan005 : public ScriptAPI::QuestRoute
{
public:
  ClsTan005() : QuestRoute( 65587 )
  {
    step( 0, Trigger::Talk, 1000691, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1000691, { prompt( 1 ), dialogue( 2 ) } ).deliver( { { 5280, 1, true } }, true );
    step( 2, Trigger::Talk, 1000542, { prompt( 3 ), dialogue( 4 ) } ).deliver( { { 5280, 1, true } } );
    step( SeqFinish, Trigger::Talk, 1000691, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( ClsTan005 );
