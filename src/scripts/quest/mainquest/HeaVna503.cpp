#include "quest/QuestRoute.h"
#include <Exd/ExdData.h>
#include <Util/UtilMath.h>

using namespace Sapphire;

// Familiar Faces
class HeaVna503 : public ScriptAPI::QuestRoute
{
  static constexpr uint32_t Lookout = 22;

public:
  HeaVna503() : QuestRoute( 67180 )
  {
    step( 0, Trigger::Talk, 1013085, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Emote, 5859631, { dialogue( 4 ) } ).when( Lookout );
    step( 2, Trigger::Emote, 5859634, { prompt( 10 ) } ).when( Lookout ).challenge( 107 );
    step( SeqFinish, Trigger::Talk, 1013089, { rewards( 17 ) } );
  }

  void onEmote( World::Quest& quest, uint64_t, uint32_t emote, Entity::Player& player ) override
  {
    // The client sends an untargeted /lookout. Resolve the quest listener from the player's position.
    if( emote != Lookout || ( quest.getSeq() != 1 && quest.getSeq() != 2 ) )
      return;
    const auto range = quest.getSeq() == 1 ? 5859631u : 5859634u;
    auto location = Common::Service< Data::ExdData >::ref().getRow< Excel::Level >( range );
    if( !location || player.getTerritoryTypeId() != location->data().TerritoryType )
      return;
    const auto& marker = location->data();
    const Common::Vector3 position{ marker.TransX, marker.TransY, marker.TransZ };
    if( Common::Util::distance( player.getPos(), position ) <= marker.RangeOnMap )
      QuestRoute::onEmote( quest, range, emote, player );
  }
};

EXPOSE_SCRIPT( HeaVna503 );
