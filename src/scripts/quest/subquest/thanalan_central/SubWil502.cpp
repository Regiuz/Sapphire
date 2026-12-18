#include "quest/subquest/FieldQuest.h"
#include <Exd/ExdData.h>
#include <Util/UtilMath.h>

using namespace Sapphire;

// Melding Materia Muchly
class SubWil502 : public ScriptAPI::FieldQuest
{
  static constexpr uint32_t Mutamix = 1001425;
  static constexpr uint32_t MutamixLayout = 2465082;
  static constexpr uint8_t MeldsRequired = 8;
  static constexpr float DemonstrationRange = 6.f;

public:
  SubWil502() : FieldQuest( 66176, Mutamix, Mutamix, 1, TurnIn::Talk, Offer::Combined )
  {
  }

  void onMateriaMelded( World::Quest& quest, Entity::Player& player, uint32_t itemId, uint32_t materiaId ) override
  {
    if( quest.getSeq() != Seq1 || !itemId || !materiaId )
      return;

    auto pMarker = Common::Service< Data::ExdData >::ref().getRow< Excel::Level >( MutamixLayout );
    if( !pMarker )
      return;

    const auto& marker = pMarker->data();
    const Common::Vector3 position{ marker.TransX, marker.TransY, marker.TransZ };
    if( player.getTerritoryTypeId() != marker.TerritoryType ||
        Common::Util::distance( player.getPos(), position ) > DemonstrationRange )
      return;

    quest.setUI8AL( quest.getUI8AL() + 1 );
    if( quest.getUI8AL() >= MeldsRequired )
      quest.setSeq( SeqFinish );
  }
};

EXPOSE_SCRIPT( SubWil502 );
