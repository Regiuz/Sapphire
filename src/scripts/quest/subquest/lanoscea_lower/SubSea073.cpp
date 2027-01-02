#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fire and Brimstone
class SubSea073 : public ScriptAPI::QuestRoute
{
public:
  SubSea073() : QuestRoute( 66021 )
  {
    step( 0, Trigger::Talk, 1002658, { prompt( 0 ) } ).give( Counter::CH, 3 );
    // Only the second and third plumes are guarded. Keep the new groups
    // clear of defeat bits 1 to 3 from saves with the old site assignments.
    step( 1, Trigger::UseItem, 2001500 ).count( Counter::AH, 3, 1 ).give( Counter::BH, 3 );
    step( 1, Trigger::UseItem, 2001501 ).count( Counter::AH, 3, 2 ).ambush( 4, { 4031980 } ).give( Counter::BH, 3 );
    step( 1, Trigger::UseItem, 2001502 ).count( Counter::AH, 3, 3 ).ambush( 5, { 4031981, 4031982 } ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1002658, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( SubSea073 );
