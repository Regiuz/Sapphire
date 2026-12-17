#include "../FieldQuest.h"

using namespace Sapphire;

// No Quarter Given
class SubFst037 : public ScriptAPI::FieldQuest
{
public:
  SubFst037() : FieldQuest( 65710, 1000612, 1000612, 2 )
  {
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
  {
    if( quest.getSeq() != Seq1 )
      return;

    static constexpr std::array< uint32_t, 3 > enemies{ 743, 744, 745 };
    std::array< uint8_t, 3 > counts{ quest.getUI8AL(), quest.getUI8BH(), quest.getUI8BL() };
    for( uint8_t i = 0; i < enemies.size(); ++i )
    {
      if( bnpc.getBNpcBaseId() != enemies[ i ] || counts[ i ] >= 2 )
        continue;

      ++counts[ i ];
      quest.setUI8AL( counts[ 0 ] );
      quest.setUI8BH( counts[ 1 ] );
      quest.setUI8BL( counts[ 2 ] );
      eventMgr().sendEventNotice( player, getId(), i, 2, counts[ i ], 2 );
      if( counts[ 0 ] >= 2 && counts[ 1 ] >= 2 && counts[ 2 ] >= 2 )
        quest.setSeq( SeqFinish );
      return;
    }
  }
};

EXPOSE_SCRIPT( SubFst037 );
