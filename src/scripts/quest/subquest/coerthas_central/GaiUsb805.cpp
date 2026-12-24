#include "quest/QuestRoute.h"

using namespace Sapphire;

// Second Lives
class GaiUsb805 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb805() : QuestRoute( 66450 )
  {
    // QuestMgr derives the client markers from the completed sites.
    step( 0, Trigger::Talk, 1006430, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002409, { dialogue( 3 ) } ).interact( 1 ).count( Counter::AH, 6, 1 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2002410, { dialogue( 5 ) } ).interact( 1 ).ambush( 2, { 4293168 } ).count( Counter::AH, 6, 2 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2002411, { dialogue( 7 ) } ).interact( 1 ).ambush( 3, { 4293169 } ).count( Counter::AH, 6, 3 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2002412, { dialogue( 9 ) } ).interact( 1 ).count( Counter::AH, 6, 4 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2002413, { dialogue( 11 ) } ).interact( 1 ).count( Counter::AH, 6, 5 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2002414, { dialogue( 13 ) } ).interact( 1 ).ambush( 6, { 4293167 } ).count( Counter::AH, 6, 6 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1006430, { prompt( 15 ), rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb805 );
