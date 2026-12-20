#include "quest/QuestRoute.h"

using namespace Sapphire;

// With a Little Elbow Grease
class GaiUsb502 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb502() : QuestRoute( 66407 )
  {
    step( 0, Trigger::Talk, 1003937, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006672, { prompt( 2 ), dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1006672, { prompt( 4 ), rewards( 5 ) } ).deliver( { { 2394, 1 } } );
  }
};

EXPOSE_SCRIPT( GaiUsb502 );
