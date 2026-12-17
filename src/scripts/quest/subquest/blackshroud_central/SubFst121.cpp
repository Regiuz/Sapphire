#include "../FieldQuest.h"

using namespace Sapphire;

// Simply the Hest
class SubFst121 : public ScriptAPI::FieldQuest
{
public:
  SubFst121() : FieldQuest( 65596, 1000105, 1004741, 2 )
  {
  }

private:
  void accept( World::Quest& quest ) override
  {
    quest.setSeq( SeqFinish );
  }

  void reward( Entity::Player& player, uint32_t choice ) override
  {
    FieldQuest::reward( player, choice );
    if( player.isQuestCompleted( getId() ) )
      player.getDutyProgress().unlock( player, 10001 );
  }
};

EXPOSE_SCRIPT( SubFst121 );
