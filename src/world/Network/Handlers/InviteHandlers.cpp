#include <Common.h>
#include <Network/CommonNetwork.h>
#include <Network/GamePacket.h>
#include <Logging/Logger.h>
#include <Network/PacketContainer.h>

#include <Network/PacketDef/Zone/ClientZoneDef.h>
#include <Service.h>

#include "Network/GameConnection.h"
#include "Session.h"

#include "Territory/Territory.h"

#include "Network/PacketWrappers/PlayerSetupPacket.h"
#include "Network/PacketWrappers/InviteUpdatePacket.h"

#include "Manager/FriendListMgr.h"
#include "Manager/PartyMgr.h"
#include "Manager/PlayerMgr.h"
#include "Manager/FreeCompanyMgr.h"

#include "Action/Action.h"

#include "WorldServer.h"
#include <ForwardsCommon.h>

using namespace Sapphire::Common;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets::Server;
using namespace Sapphire::Network::Packets::WorldPackets::Client;
using namespace Sapphire::Network::Packets::WorldPackets;
using namespace Sapphire::World::Manager;


void Sapphire::Network::GameConnection::inviteHandler( const FFXIVARR_PACKET_RAW& inPacket, Entity::Player& player )
{
  const auto packet = ZoneChannelPacket< Client::FFXIVIpcInvite >( inPacket );

  const auto length = strnlen( packet.data().TargetName, sizeof( packet.data().TargetName ) );
  if( !length || length == sizeof( packet.data().TargetName ) )
    return;
  const std::string name( packet.data().TargetName, length );
  const bool companyInvite = packet.data().AuthType == HierarchyType::FCCREATE ||
                             packet.data().AuthType == HierarchyType::FREECOMPANY;

  auto& playerMgr = Common::Service< World::Manager::PlayerMgr >::ref();
  auto& server = Common::Service< Sapphire::World::WorldServer >::ref();
  auto pTargetPlayer = companyInvite ? playerMgr.findPlayer( name ) : playerMgr.getPlayer( name );

  if( !pTargetPlayer )
  {
    if( !companyInvite )
      return;
    auto& fcMgr = Common::Service< FreeCompanyMgr >::ref();
    const bool petition = packet.data().AuthType == HierarchyType::FCCREATE;
    if( !fcMgr.inviteCompanion( player, name, petition ) )
      return;
    auto inviteResultPacket = makeZonePacket< WorldPackets::Server::FFXIVIpcInviteResult >( player.getId() );
    auto& data = inviteResultPacket->data();
    data.AuthType = packet.data().AuthType;
    strncpy( data.TargetName, name.c_str(), sizeof( data.TargetName ) - 1 );
    data.TargetName[ sizeof( data.TargetName ) - 1 ] = '\0';
    server.queueForPlayer( player.getCharacterId(), inviteResultPacket );
    return;
  }

  switch( packet.data().AuthType )
  {
    case HierarchyType::PCPARTY:
    {
      auto inviteResultPacket = makeZonePacket< WorldPackets::Server::FFXIVIpcInviteResult >( player.getId() );
      auto& data = inviteResultPacket->data();
      data.AuthType = packet.data().AuthType;
      strcpy( data.TargetName, packet.data().TargetName );
      server.queueForPlayer( player.getCharacterId(), inviteResultPacket );

      auto invitePacket = makeInviteUpdatePacket( player, Common::Util::getTimeSeconds() + 30, packet.data().AuthType, 1, InviteUpdateType::NEW_INVITE );
      server.queueForPlayer( pTargetPlayer->getCharacterId(), invitePacket );

      break;
    }

    case HierarchyType::FRIENDLIST:
    {
      auto inviteResultPacket = makeZonePacket< FFXIVIpcInviteResult >( player.getId() );
      auto& data = inviteResultPacket->data();
      data.AuthType = packet.data().AuthType;
      strcpy( data.TargetName, packet.data().TargetName );
      server.queueForPlayer( player.getCharacterId(), inviteResultPacket );

      auto invitePacket = makeInviteUpdatePacket( player, 0, packet.data().AuthType, 1, InviteUpdateType::NEW_INVITE );
      server.queueForPlayer( pTargetPlayer->getCharacterId(), invitePacket );
      auto& flMgr = Common::Service< FriendListMgr >::ref();

      // add support to adding offline players
      auto target = playerMgr.getPlayer( data.TargetName );
      if( !target )
        return;

      flMgr.onInviteCreate( player, *target );

      break;
    }
    case HierarchyType::AUTOPARTY:
      break;
    case HierarchyType::FCCREATE:
    case HierarchyType::FREECOMPANY:
    {
      auto& fcMgr = Common::Service< FreeCompanyMgr >::ref();
      if( !fcMgr.requestInvite( player, *pTargetPlayer,
                                packet.data().AuthType == HierarchyType::FCCREATE ) )
        break;
      auto inviteResultPacket = makeZonePacket< WorldPackets::Server::FFXIVIpcInviteResult >( player.getId() );
      auto& data = inviteResultPacket->data();
      data.AuthType = packet.data().AuthType;
      strncpy( data.TargetName, packet.data().TargetName, sizeof( data.TargetName ) - 1 );
      data.TargetName[ sizeof( data.TargetName ) - 1 ] = '\0';
      server.queueForPlayer( player.getCharacterId(), inviteResultPacket );
      auto invitePacket = makeInviteUpdatePacket( player, Common::Util::getTimeSeconds() + 300,
                                                  packet.data().AuthType, 1, InviteUpdateType::NEW_INVITE );
      server.queueForPlayer( pTargetPlayer->getCharacterId(), invitePacket );
      break;
    }
    case HierarchyType::FCJOINREQUEST:
      break;
    case HierarchyType::PARTYCANCEL:
      break;
  }
}

void Sapphire::Network::GameConnection::inviteReplyHandler( const FFXIVARR_PACKET_RAW& inPacket, Entity::Player& player )
{
  const auto packet = ZoneChannelPacket< Client::FFXIVIpcInviteReply >( inPacket );
  const auto& data = packet.data();

  auto& playerMgr = Common::Service< World::Manager::PlayerMgr >::ref();
  auto& server = Common::Service< Sapphire::World::WorldServer >::ref();
  const bool companyInvite = data.AuthType == HierarchyType::FCCREATE || data.AuthType == HierarchyType::FREECOMPANY;
  auto pPlayer = companyInvite ? playerMgr.findPlayer( data.InviteCharacterID ) : playerMgr.getPlayer( data.InviteCharacterID );

  if( !pPlayer )
    return;

  auto inviteReplyPacket = makeZonePacket< FFXIVIpcInviteReplyResult >( player.getId() );
  auto& inviteReplyData = inviteReplyPacket->data();
  inviteReplyData.Answer = data.Answer;

  switch( data.AuthType )
  {
    case HierarchyType::PCPARTY:
    {
      auto& partyMgr = Common::Service< PartyMgr >::ref();

      uint8_t result = InviteUpdateType::REJECT_INVITE;
      if( data.Answer == InviteReplyType::ACCEPT )
      {
        partyMgr.onJoin( player, *pPlayer );
        result = InviteUpdateType::ACCEPT_INVITE;
      }

      auto inviteUpPacket = makeInviteUpdatePacket( player, Common::Util::getTimeSeconds() + 30, data.AuthType, 1, result );
      server.queueForPlayer( pPlayer->getCharacterId(), inviteUpPacket );

      inviteReplyData.AuthType = data.AuthType;
      strcpy( inviteReplyData.InviteCharacterName, pPlayer->getName().c_str() );
      server.queueForPlayer( player.getCharacterId(), inviteReplyPacket );

      break;
    }
    case HierarchyType::FRIENDLIST:
    {
      auto& flMgr = Common::Service< FriendListMgr >::ref();

      uint8_t result;
      if( data.Answer == InviteReplyType::ACCEPT )
      {
        flMgr.onInviteAccept( player, *pPlayer );
        result = InviteUpdateType::ACCEPT_INVITE;
      }
      else
      {
        flMgr.onInviteDecline( player, *pPlayer );
        result = InviteUpdateType::REJECT_INVITE;
      }

      auto inviteUpPacket = makeInviteUpdatePacket( player, 0, data.AuthType, 1, result );
      server.queueForPlayer( pPlayer->getCharacterId(), inviteUpPacket );

      inviteReplyData.AuthType = data.AuthType;
      strcpy( inviteReplyData.InviteCharacterName, pPlayer->getName().c_str() );
      server.queueForPlayer( player.getCharacterId(), inviteReplyPacket );

      break;
    }
    case HierarchyType::AUTOPARTY:
      break;
    case HierarchyType::FCCREATE:
    case HierarchyType::FREECOMPANY:
    {
      auto& fcMgr = Common::Service< FreeCompanyMgr >::ref();
      const bool accept = data.Answer == InviteReplyType::ACCEPT;
      const bool ok = fcMgr.answerInvite( *pPlayer, player,
                                          data.AuthType == HierarchyType::FCCREATE, accept );
      auto inviteUpPacket = makeInviteUpdatePacket( player, Common::Util::getTimeSeconds() + 300,
                                                    data.AuthType, 1,
                                                    ( ok && accept ) ? InviteUpdateType::ACCEPT_INVITE
                                                                     : InviteUpdateType::REJECT_INVITE );
      server.queueForPlayer( pPlayer->getCharacterId(), inviteUpPacket );
      inviteReplyData.AuthType = data.AuthType;
      strncpy( inviteReplyData.InviteCharacterName, pPlayer->getName().c_str(),
               sizeof( inviteReplyData.InviteCharacterName ) - 1 );
      inviteReplyData.InviteCharacterName[ sizeof( inviteReplyData.InviteCharacterName ) - 1 ] = '\0';
      server.queueForPlayer( player.getCharacterId(), inviteReplyPacket );
      break;
    }
    case HierarchyType::FCJOINREQUEST:
      break;
    case HierarchyType::PARTYCANCEL:
      break;
  }
}
