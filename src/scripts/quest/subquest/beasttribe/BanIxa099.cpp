#include "IxalQuest.h"

using namespace Sapphire;

// Deliverance
class BanIxa099 : public ScriptAPI::IxalQuest
{
public:
  BanIxa099() : IxalQuest( 67105 )
  {
    step( 0, Trigger::Talk, 1009201, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009200, { dialogue( 2 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Talk, 1009201, { rewards( 4 ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t target ) override
  {
    if( quest.getSeq() == 1 && target == 1009200 )
      World::Manager::PlayerMgr::sendServerNotice( player,
        "Use !supply <item ID> here to deliver crafted goods. Quota {}/100.", quest.getUI8A() );
    IxalQuest::onTalk( quest, player, target );
  }
};

EXPOSE_SCRIPT( BanIxa099 );
