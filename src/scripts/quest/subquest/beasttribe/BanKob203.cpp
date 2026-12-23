#include "quest/QuestRoute.h"

using namespace Sapphire;

// Armed and Dangerous
class BanKob203 : public ScriptAPI::QuestRoute
{
public:
  BanKob203() : QuestRoute( 66873 )
  {
    step( 0, Trigger::Talk, 1005929, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1005932, { dialogue( 2 ) } ).give( Counter::DH, 1 );
    step( 2, Trigger::Talk, 2003685, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003685 ).count( Counter::AH, 1 ).ambush( 1, { 4621988, 4621989, 4621990, 4621991 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2003686, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003686 ).count( Counter::AH, 1 ).ambush( 5, { 4621992, 4621993, 4621994, 4621995 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2003687, { dialogue( 12, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003687 ).count( Counter::AH, 1 ).ambush( 9, { 4621997, 4621998, 4621999, 4622000 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2003688, { dialogue( 16, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003688 ).count( Counter::AH, 1 ).ambush( 13, { 4622001, 4622002, 4622003, 4622004 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2003689, { dialogue( 20, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003689 ).count( Counter::AH, 1 ).ambush( 21, { 4622021, 4622022, 4622023, 4622024 } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1005932, { prompt( 36 ), dialogue( 37 ) } );
    step( SeqFinish, Trigger::Talk, 1005929, { rewards( 49 ) } );
  }
};

EXPOSE_SCRIPT( BanKob203 );
