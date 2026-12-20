#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sylph-management
class ManFst304 : public ScriptAPI::QuestRoute
{
public:
  ManFst304() : QuestRoute( 66049 )
  {
    step( 0, Trigger::Talk, 1005128, { prompt( 0 ), dialogue( 1, CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1000168, { rewards( 2 ) } );
  }

  void onSequenceChanged( World::Quest& quest, Entity::Player& player ) override
  {
    // Scene 1 sets SKIP_FINALIZE_AUTO_FADEIN. Return to the same spot in
    // the Solar once the offer succeeds, as in A Hero in the Making.
    if( quest.getSeq() == SeqFinish )
      warpMgr().requestWarp( player, Common::WARP_TYPE_NORMAL, player.getPos(), player.getRot() );
  }
};

EXPOSE_SCRIPT( ManFst304 );
