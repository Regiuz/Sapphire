#include "QuestRequirements.h"

#include <Actor/Player.h>
#include <Exd/ExdData.h>
#include <Service.h>

namespace Sapphire::World::QuestRequirements
{
  bool meetsClassLevel( const Excel::Quest& quest, const Entity::Player& player )
  {
    auto& exd = Common::Service< Data::ExdData >::ref();
    const auto job = static_cast< uint8_t >( player.getClass() );
    auto pPrimary = exd.getRow< Excel::ClassJobCategory >( quest.ClassJob );
    if( !pPrimary || job >= std::size( pPrimary->data().ClassJob ) || !pPrimary->data().ClassJob[ job ] ||
        player.getLevel() < quest.ClassLevel )
      return false;

    // The second category is a prerequisite on a learned class. It need not be equipped.
    if( quest.ClassJob2 <= 1 || !quest.ClassLevel2 )
      return true;

    auto pSecondary = exd.getRow< Excel::ClassJobCategory >( quest.ClassJob2 );
    if( !pSecondary )
      return false;

    const auto& jobs = pSecondary->data().ClassJob;
    for( size_t i = 1; i < std::size( jobs ); ++i )
    {
      if( jobs[ i ] && player.getLevelForClass( static_cast< Common::ClassJob >( i ) ) >= quest.ClassLevel2 )
        return true;
    }
    return false;
  }
}// namespace Sapphire::World::QuestRequirements
