#include "quest/QuestRoute.h"

using namespace Sapphire;

// Forged in Flame
class BanAma203 : public ScriptAPI::QuestRoute
{
public:
  BanAma203() : QuestRoute( 66770 )
  {
    step( 0, Trigger::Talk, 1005551, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003015 ).count( Counter::AL, 4, 1 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2003016 ).count( Counter::AL, 4, 2 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2003017 ).count( Counter::AL, 4, 3 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2003018 ).count( Counter::AL, 4, 4 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2003019 ).count( Counter::AL, 4, 5 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2003020 ).count( Counter::AL, 4, 6 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2003021 ).count( Counter::AL, 4, 7 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2003022 ).count( Counter::AL, 4, 8 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1005551, { prompt( 19 ), rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( BanAma203 );
