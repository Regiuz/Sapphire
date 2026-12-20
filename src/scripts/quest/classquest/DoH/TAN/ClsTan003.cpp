#include "quest/QuestRoute.h"

using namespace Sapphire;

// Working Hells for Leather
class ClsTan003 : public ScriptAPI::QuestRoute
{
public:
  ClsTan003() : QuestRoute( 65672 )
  {
    step( 0, Trigger::Talk, 1000691, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1000691, { prompt( 1 ), dialogue( 2 ) } ).deliver( { { 3772, 1 }, { 4308, 1 } } );
    step( SeqFinish, Trigger::Emote, 1000681, { rewards( 5 ) } ).when( 19 );
  }
};

EXPOSE_SCRIPT( ClsTan003 );
