#include "quest/QuestRoute.h"

using namespace Sapphire;

// Of Sylphs and Spriggans
class GaiUsc304 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc304() : QuestRoute( 66507 )
  {
    step( 0, Trigger::Talk, 1000580, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007573, { dialogue( 4 ) } ).ambush( 1, { 4300421 } ).guardedBy( 4300435 );
    step( 2, Trigger::Talk, 1000580, { dialogue( 7 ) } );
    step( 2, Trigger::Talk, 1006714, { dialogue( 8 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Talk, 1006716, { rewards( 9 ) } );
    step( SeqFinish, Trigger::Talk, 1006714, { dialogue( 10 ) } ).withoutProgress();
  }
};

EXPOSE_SCRIPT( GaiUsc304 );
