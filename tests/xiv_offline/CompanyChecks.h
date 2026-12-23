#pragma once

#include <xiv_offline/LivingWorld.h>
#include <xiv_offline/AdventurerLife.h>
#include "Network/PacketWrappers/CompanyProfilePacket.h"
#include "Network/PacketWrappers/InspectPacket.h"

namespace Sapphire::World::Tests
{
  inline bool validateCompanyProfile( Entity::Player& owner, Entity::PlayerPtr actor, uint16_t slot )
  {
    using namespace Network::Packets::WorldPackets::Server;
    const auto packet = makeCompanyProfile( owner, actor->getId(), 0 );
    if( !packet )
      return false;

    const auto& d = packet->data();

    const auto* fc = LivingWorld::companyForSlot( slot );

    if( !fc )
    {
      if( d.FreeCompanyID != 0 )
        return false;
      if( d.FreeCompanyName[ 0 ] != '\0' )
        return false;
      if( d.FcTag[ 0 ] != '\0' )
        return false;
      if( d.MasterCharacterName[ 0 ] != '\0' )
        return false;
      if( d.TotalMemberCount != 0 )
        return false;
      if( d.GrandCompanyID != 0 )
        return false;
    }
    else
    {
      if( d.FreeCompanyID != fc->id )
        return false;
      if( std::string( d.FreeCompanyName ) != fc->name )
        return false;
      if( std::string( d.FcTag ) != fc->tag )
        return false;
      if( std::string( d.MasterCharacterName ) != fc->master )
        return false;
      if( d.TotalMemberCount != fc->members.size() )
        return false;
      if( d.GrandCompanyID != fc->alliance )
        return false;
    }

    if( d.TargetEntityID != actor->getId() )
      return false;

    const auto e = LivingWorld::enlistment( slot );
    InspectPacket inspect( owner, actor );

    if( e.gc != inspect.data().GrandCompany )
      return false;
    if( e.rank != inspect.data().GrandCompanyRank )
      return false;

    const auto byCharacter = makeCompanyProfile( owner, 0, actor->getCharacterId() );
    if( !byCharacter )
      return false;

    if( byCharacter->data().FreeCompanyID != d.FreeCompanyID )
      return false;

    const auto packetMismatch = makeCompanyProfile( owner, actor->getId(), actor->getCharacterId() + 1 );
    if( !packetMismatch )
      return false;

    if( packetMismatch->data().FreeCompanyID != 0 )
      return false;

    return true;
  }
}// namespace Sapphire::World::Tests
