#pragma once

#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <Network/GamePacket.h>
#include <Service.h>
#include "Actor/Player.h"
#include "Manager/FreeCompanyMgr.h"
#include "Manager/PlayerMgr.h"
#include <xiv_offline/LivingWorld.h>
#include <xiv_offline/AdventurerLife.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  inline auto makeCompanyProfile( Entity::Player& viewer, uint32_t entityId, uint64_t characterId )
  {
    auto packet = makeZonePacket< FFXIVIpcGetFcProfileResult >( viewer.getId() );
    auto& data = packet->data();
    data.TargetEntityID = entityId;
    data.TargetCharacterID = characterId;

    // 3.3 returns the target identifiers and an empty profile for no membership.
    if( const auto* fc = World::LivingWorld::companyProfile( viewer, entityId, characterId ) )
    {
      data.FreeCompanyID = fc->id;
      data.LandID = Common::INVALID_GAME_OBJECT_ID64;
      data.TotalMemberCount = static_cast< uint16_t >( fc->members.size() );
      data.FcRank = fc->rank;
      data.FcStatus = static_cast< uint8_t >( Common::FreeCompanyStatus::Normal );
      data.GrandCompanyID = fc->alliance;
      data.CreateDate = fc->created;

      fc->name.copy( data.FreeCompanyName, sizeof( data.FreeCompanyName ) - 1 );
      fc->tag.copy( data.FcTag, sizeof( data.FcTag ) - 1 );
      fc->motto.copy( data.CompanyMotto, sizeof( data.CompanyMotto ) - 1 );
      fc->master.copy( data.MasterCharacterName, sizeof( data.MasterCharacterName ) - 1 );
      return packet;
    }

    auto& mgr = Common::Service< World::Manager::FreeCompanyMgr >::ref();
    auto fc = mgr.companionCompany( viewer, entityId );
    if( fc )
    {
      auto target = World::LivingWorld::inspect( viewer, entityId );
      if( !target || ( characterId && target->getCharacterId() != characterId ) )
        return packet;
    }
    else if( entityId && entityId != Common::INVALID_GAME_OBJECT_ID )
    {
      auto target = Common::Service< World::Manager::PlayerMgr >::ref().findPlayer( entityId );
      if( !target || target->isActingAsGm() || ( characterId && target->getCharacterId() != characterId ) )
        return packet;
      characterId = target->getCharacterId();
    }
    if( !fc && !characterId )
      return packet;
    if( !fc )
      fc = mgr.getPlayerFreeCompany( characterId );
    if( !fc || fc->getFcStatus() != Common::FreeCompanyStatus::Normal )
      return packet;

    data.FreeCompanyID = fc->getId();
    data.CrestID = fc->getCrest();
    const auto master = World::Manager::FreeCompanyMgr::memberName( *fc, fc->getMasterId() );
    master.copy( data.MasterCharacterName, sizeof( data.MasterCharacterName ) - 1 );
    data.LandID = Common::INVALID_GAME_OBJECT_ID64;
    data.OnlineMemberCount = mgr.onlineMemberCount( viewer, *fc );
    data.TotalMemberCount = static_cast< uint16_t >( fc->getMemberIdList().size() );
    data.FcRank = fc->getRank();
    data.FcStatus = static_cast< uint8_t >( fc->getFcStatus() );
    data.GrandCompanyID = fc->getGrandCompany();
    data.CreateDate = fc->getCreateDate();
    fc->getName().copy( data.FreeCompanyName, sizeof( data.FreeCompanyName ) - 1 );
    fc->getTag().copy( data.FcTag, sizeof( data.FcTag ) - 1 );
    fc->getFcMotto().copy( data.CompanyMotto, sizeof( data.CompanyMotto ) - 1 );
    data.FcActivity = fc->getActivity();
    data.FcRole = fc->getRole();
    data.FcActiveTimeFlag = fc->getActiveTime();
    data.FcJoinRequestFlag = fc->getJoinRequest();
    return packet;
  }
}
