#include <Common.h>
#include <Util/Util.h>
#include <Network/CommonNetwork.h>
#include <Network/GamePacket.h>

#include <Network/PacketContainer.h>
#include <Exd/ExdData.h>
#include <Service.h>
#include <Network/PacketDef/Zone/ClientZoneDef.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>

#include "Network/GameConnection.h"

#include "Session.h"
#include "Actor/Player.h"
#include "FreeCompany/FreeCompany.h"
#include "Manager/FreeCompanyMgr.h"
#include "Manager/PlayerMgr.h"
#include "Network/PacketWrappers/CompanyProfilePacket.h"
#include <WorldServer.h>
#include "FreeCompany/FcActions.h"
#include <ctime>
#include <Event/EventHandler.h>
#include <Network/PacketWrappers/FreeCompanyResultPacket.h>

using namespace Sapphire::Common;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets::Server;
using namespace Sapphire::Network::Packets::WorldPackets;
using namespace Sapphire::World::Manager;

namespace
{
  struct FFXIVIpcBuyFcAction
  {
    uint8_t ActionId;
    uint8_t reserved[ 7 ];
  };
  static_assert( sizeof( FFXIVIpcBuyFcAction ) == 8,
    "BuyFcAction payload must be 8 bytes" );

  // Match the eight-byte alignment of the 3.3 board and motto payloads.
  struct alignas( 8 ) CompanyBoardResult : FFXIVIpcGetCompanyBoardResult {};
  static_assert( sizeof( CompanyBoardResult ) == 200,
    "GetCompanyBoardResult response must be 200 bytes" );

  struct alignas( 8 ) CompanyMottoResult : FFXIVIpcGetCompanyMottoResult {};
  static_assert( sizeof( CompanyMottoResult ) == 208,
    "GetCompanyMottoResult response must be 208 bytes" );
}

void Sapphire::Network::GameConnection::getFcInviteListHandler( const Packets::FFXIVARR_PACKET_RAW& inPacket, Entity::Player& player )
{
  auto& fcMgr = Common::Service< FreeCompanyMgr >::ref();
  fcMgr.sendFcInviteList( player );
}

void Sapphire::Network::GameConnection::getFcStatus( const Packets::FFXIVARR_PACKET_RAW& inPacket, Entity::Player& player )
{
  auto& fcMgr = Common::Service< FreeCompanyMgr >::ref();
  auto raw = inPacket;
  const auto opcode = Common::Util::getOpCode( raw );
  if( opcode == Client::GetFcStatus )
    return fcMgr.sendFcStatus( player );
  auto fc = fcMgr.getPlayerFreeCompany( player.getCharacterId() );
  if( !fc || fc->getFcStatus() != Common::FreeCompanyStatus::Normal )
    return;
  auto& server = Common::Service< World::WorldServer >::ref();
  const auto sendActions = [ & ]()
  {
    const auto now = static_cast< uint32_t >( std::time( nullptr ) );
    if( World::FcActions::expire( *fc, now ) )
      fcMgr.dbUpdateFc( *fc );
    auto packet = makeZonePacket< FFXIVIpcGetFcActionResult >( player.getId() );
    auto* pPacket = &packet->data();

    pPacket->CharacterID = player.getCharacterId();

    for( auto i = 0; i < 3; ++i )
    {
      pPacket->ActiveActionList[ i ] = static_cast< uint32_t >( fc->getActiveActionIdArr()[ i ] );
      pPacket->ActiveActionLeftTime[ i ] = fc->getActiveActionIdArr()[ i ] ? static_cast< uint32_t >( fc->getActiveActionTimeLeftArr()[ i ] - now ) : 0;
    }

    for( auto i = 0; i < 15; ++i )
      pPacket->StockActionList[ i ] = static_cast< uint32_t >( fc->getActionStockArr()[ i ] );

    server.queueForPlayer( player.getCharacterId(), packet );
  };

  const auto sendHeader = [ & ]()
  {
    auto packet = makeZonePacket< FFXIVIpcGetFcHeaderResult >( player.getId() );
    auto* header = &packet->data();

    header->FreeCompanyID = fc->getId();
    header->CrestID = fc->getCrest();
    header->FcPoint = fc->getPoints();
    header->FcCredit = fc->getCredit();
    header->CurrentPoint = static_cast< uint32_t >( fc->getPoints() );
    header->GrandCompanyID = fc->getGrandCompany();
    header->FcRank = fc->getRank();
    fc->getName().copy( header->FreeCompanyName, sizeof( header->FreeCompanyName ) - 1 );
    fc->getTag().copy( header->FcTag, sizeof( header->FcTag ) - 1 );

    header->OnlineMemberCount = fcMgr.onlineMemberCount( player, *fc );
    header->TotalMemberCount = static_cast< uint16_t >( fc->getMemberIdList().size() );

    server.queueForPlayer( player.getCharacterId(), packet );
  };

  const auto sendHierarchy = [&]( bool lite )
  {
    const auto initFcHierarchy = [ &fc ]( auto* pPacket )
    {
      for( uint8_t i = 0; i < 16; ++i )
      {
        auto& rank = pPacket->FcHierarchyList[ i ];
        rank.SortNo = fc->ranks().exists( i ) ? fc->ranks().rows[ i ].sort : i;
        if( i == 0 )
          rank.Authority = FcMasterAuthority;
        else if( fc->ranks().exists( i ) )
          std::memcpy( rank.Authority.bytes, fc->ranks().rows[ i ].permissions.data(), sizeof( rank.Authority.bytes ) );
      }
      for( auto id : fc->getMemberIdList() )
        ++pPacket->FcHierarchyList[ fc->getHierarchyType( id ) ].Count;
    };

    if( lite )
    {
      auto packet = makeZonePacket< FFXIVIpcGetFcHierarchyLiteResult >( player.getId() );
      initFcHierarchy( &packet->data() );
      server.queueForPlayer( player.getCharacterId(), packet );
    }
    else
    {
      auto packet = makeZonePacket< FFXIVIpcGetFcHierarchyResult >( player.getId() );
      auto* pPacket = &packet->data();

      strncpy( pPacket->MasterCharacterName,
           FreeCompanyMgr::memberName( *fc, fc->getMasterId() ).c_str(),
           sizeof( pPacket->MasterCharacterName ) - 1 );

      for( uint8_t i = 0; i < 16; ++i )
      {
        if( fc->ranks().exists( i ) )
          strncpy( pPacket->FcHierarchyList[ i ].HierarchyName, fc->ranks().rows[ i ].name.c_str(),
                   sizeof( pPacket->FcHierarchyList[ i ].HierarchyName ) - 1 );
      }

      initFcHierarchy( pPacket );
      server.queueForPlayer( player.getCharacterId(), packet );
    }
  };

  // FCActivity row IDs differ from FreeCompanyResult result types.
  const auto addActivity = [ & ]( FreeCompany& staged, uint16_t type, uint32_t param = 0,
                                  const std::string& rankName = std::string{} )
  {
    staged.history.add( { player.getCharacterId(), static_cast< uint32_t >( std::time( nullptr ) ), param,
                          type, static_cast< uint8_t >( player.getGender() ), player.getName(), rankName } );
  };

  const auto refreshMembers = [ & ]( uint64_t targetId = 0 )
  {
    auto& playerMgr = Common::Service< PlayerMgr >::ref();
    for( auto id : fc->getMemberIdList() )
    {
      if( ( targetId && targetId != id ) || id == player.getCharacterId() )
        continue;
      auto member = playerMgr.findPlayer( id );
      if( !member || !member->isConnected() )
        continue;
      fcMgr.sendFcStatus( *member );
    }
  };

  const auto finishRank = [&]( FreeCompany& staged, uint8_t rank, FreeCompanyResultPacket::ResultType type, bool valid )
  {
    if( valid && fc->canEditRanks( player.getCharacterId(), staged ) )
    {
      const auto name = type == FreeCompanyResultPacket::RemoveHierarchy ? fc->ranks().rows[ rank ].name :
                        type == FreeCompanyResultPacket::SortHierarchy ? fc->getName() : staged.ranks().rows[ rank ].name;
      const uint16_t activity = type == FreeCompanyResultPacket::AddHierarchy ? 18 :
                                type == FreeCompanyResultPacket::RemoveHierarchy ? 19 :
                                type == FreeCompanyResultPacket::SortHierarchy ? 20 :
                                type == FreeCompanyResultPacket::SetHierarchyName ? 30 : 17;
      addActivity( staged, activity, 0, activity == 20 ? "" : name );
      if( !fcMgr.dbUpdateFc( staged, fc.get() ) )
      {
        sendHierarchy( false );
        return;
      }
      *fc = std::move( staged );
      refreshMembers();
      server.queueForPlayer( player.getCharacterId(), makeFcResult( player, fc->getId(), rank,
        type, 0, FreeCompanyResultPacket::Execute, name, "" ) );
    }
    sendHierarchy( false );
  };

  switch( opcode )
  {
    case Client::FcMoveHierarchyMember:
    {
      if( inPacket.data.size() != sizeof( FFXIVARR_IPC_HEADER ) + 24 )
        return;
      const auto* payload = inPacket.data.data() + sizeof( FFXIVARR_IPC_HEADER );
      uint64_t fcId = 0;
      uint64_t targetId = 0;
      uint8_t rank = 0;
      std::memcpy( &fcId, payload, sizeof( uint64_t ) );
      std::memcpy( &targetId, payload + 8, sizeof( uint64_t ) );
      std::memcpy( &rank, payload + 16, sizeof( uint8_t ) );

      if( fcId != fc->getId() || !fc->canAssignRank( player.getCharacterId(), targetId, rank ) )
        return;

      auto staged = *fc;
      auto* pMember = staged.getMemberDetails( targetId );
      if( !pMember )
        return;

      pMember->hierarchyId = rank;
      const auto targetName = FreeCompanyMgr::memberName( *fc, targetId );
      staged.history.add( { targetId, static_cast< uint32_t >( std::time( nullptr ) ), 0, 11, 0,
                            targetName, staged.ranks().rows[ rank ].name } );
      if( !fcMgr.dbUpdateFc( staged, fc.get() ) )
        return;

      *fc = std::move( staged );
      refreshMembers( targetId );
      server.queueForPlayer( player.getCharacterId(), makeFcResult( player, fc->getId(), rank,
        FreeCompanyResultPacket::MoveHierarchy, 0, FreeCompanyResultPacket::Execute,
        fc->ranks().rows[ rank ].name, targetName ) );
      sendHierarchy( false );
      sendHeader();
      break;
    }
    case Client::FcAddHierarchy:
    case Client::FcSetHierarchyName:
    {
      if( inPacket.data.size() != sizeof( FFXIVARR_IPC_HEADER ) + 56 )
        return;
      const auto* payload = inPacket.data.data() + sizeof( FFXIVARR_IPC_HEADER );
      const auto* text = reinterpret_cast< const char* >( payload + 9 );
      const std::string name( text, strnlen( text, 46 ) );
      auto staged = *fc;
      if( opcode == Client::FcAddHierarchy )
      {
        const auto rank = staged.ranks().add( name );
        finishRank( staged, payload[ 8 ], FreeCompanyResultPacket::AddHierarchy, rank >= 0 && rank == payload[ 8 ] );
      }
      else
        finishRank( staged, payload[ 8 ], FreeCompanyResultPacket::SetHierarchyName, staged.ranks().rename( payload[ 8 ], name ) );
      break;
    }
    case Client::FcRemoveHierarchy:
    {
      if( inPacket.data.size() != sizeof( FFXIVARR_IPC_HEADER ) + 16 )
        return;
      const auto rank = inPacket.data[ sizeof( FFXIVARR_IPC_HEADER ) + 8 ];
      auto staged = *fc;
      finishRank( staged, rank, FreeCompanyResultPacket::RemoveHierarchy, staged.removeRank( rank ) );
      break;
    }
    case Client::FcSetAuthorityList:
    {
      if( inPacket.data.size() != sizeof( FFXIVARR_IPC_HEADER ) + 48 )
        return;

      const auto rank = inPacket.data[ sizeof( FFXIVARR_IPC_HEADER ) + 8 ];
      const auto* permissions = &inPacket.data[ sizeof( FFXIVARR_IPC_HEADER ) + 16 ];

      const bool valid = rank != 0 && fc->ranks().exists( rank );

      auto staged = *fc;
      if( valid )
      {
        auto& row = staged.ranks().rows[ rank ];
        std::copy( permissions, permissions + 32, row.permissions.begin() );
      }

      finishRank( staged, rank, FreeCompanyResultPacket::SetAuthorityList, valid );
      break;
    }
    case Client::FcSortHierarchy:
    {
      if( inPacket.data.size() != sizeof( FFXIVARR_IPC_HEADER ) + 24 )
        return;
      auto staged = *fc;
      std::array< uint8_t, 16 > sort{};
      std::copy_n( inPacket.data.data() + sizeof( FFXIVARR_IPC_HEADER ) + 8, sort.size(), sort.begin() );
      finishRank( staged, 0, FreeCompanyResultPacket::SortHierarchy, staged.ranks().reorder( sort ) );
      break;
    }
    case Client::SetCompanyBoard:
    {
      if( inPacket.data.size() != sizeof( FFXIVARR_IPC_HEADER ) + 200 )
        return;
      const auto* payload = inPacket.data.data() + sizeof( FFXIVARR_IPC_HEADER );
      const auto* text = reinterpret_cast< const char* >( payload );
      if( !std::memchr( text, '\0', 193 ) )
        return;
      if( !fc->hasAuthority( player.getCharacterId(), FreeCompany::Board ) )
        return;
      auto staged = *fc;
      staged.setFcBoard( std::string( text, strnlen( text, 192 ) ) );
      addActivity( staged, 24 );
      if( !fcMgr.dbUpdateFc( staged ) )
        return;
      *fc = std::move( staged );
      server.queueForPlayer( player.getCharacterId(), makeFcResult( player, fc->getId(), 0,
        FreeCompanyResultPacket::SetCompanyBoard, 0, FreeCompanyResultPacket::Execute, fc->getName(), "" ) );
      break;
    }
    case Client::GetCompanyBoard:
    {
      if( inPacket.data.size() < sizeof( FFXIVARR_IPC_HEADER ) + sizeof( Client::FFXIVIpcGetCompanyBoard ) )
        return;

      const auto packet = ZoneChannelPacket< Client::FFXIVIpcGetCompanyBoard >( inPacket );

      auto packetOut = makeZonePacket< CompanyBoardResult >( player.getId() );
      packetOut->data().Type = packet.data().Type;
      fc->getFcBoard().copy( packetOut->data().CompanyBoard, sizeof( packetOut->data().CompanyBoard ) - 1 );
      server.queueForPlayer( player.getCharacterId(), packetOut );
      break;
    }
    case Client::SetCompanyMotto:
    {
      if( inPacket.data.size() != sizeof( FFXIVARR_IPC_HEADER ) + 200 )
        return;
      const auto* payload = inPacket.data.data() + sizeof( FFXIVARR_IPC_HEADER );
      const auto* text = reinterpret_cast< const char* >( payload + 6 );
      if( !std::memchr( text, '\0', 193 ) )
        return;
      if( !fc->hasAuthority( player.getCharacterId(), FreeCompany::Profile ) )
        return;
      uint16_t activity;
      uint16_t role;
      std::memcpy( &activity, payload, sizeof( activity ) );
      std::memcpy( &role, payload + 2, sizeof( role ) );
      auto staged = *fc;
      staged.setActivity( activity );
      staged.setRole( role );
      staged.setActiveTime( payload[ 4 ] );
      staged.setJoinRequest( payload[ 5 ] );
      staged.setFcMotto( std::string( text, strnlen( text, 192 ) ) );
      addActivity( staged, 25 );
      if( !fcMgr.dbUpdateFc( staged ) )
        return;
      *fc = std::move( staged );
      server.queueForPlayer( player.getCharacterId(), makeFcResult( player, fc->getId(), 0,
        FreeCompanyResultPacket::SetCompanyMotto, 0, FreeCompanyResultPacket::Execute, fc->getName(), "" ) );
      break;
    }
    case Client::GetCompanyMotto:
    {
      if( inPacket.data.size() < sizeof( FFXIVARR_IPC_HEADER ) + sizeof( Client::FFXIVIpcGetCompanyMotto ) )
        return;

      const auto packet = ZoneChannelPacket< Client::FFXIVIpcGetCompanyMotto >( inPacket );

      auto packetOut = makeZonePacket< CompanyMottoResult >( player.getId() );
      packetOut->data().Type = packet.data().Type;
      fc->getFcMotto().copy( packetOut->data().CompanyMotto, sizeof( packetOut->data().CompanyMotto ) - 1 );
      packetOut->data().FcActivity = fc->getActivity();
      packetOut->data().FcRole = fc->getRole();
      packetOut->data().FcActiveTimeFlag = fc->getActiveTime();
      packetOut->data().FcJoinRequestFlag = fc->getJoinRequest();
      server.queueForPlayer( player.getCharacterId(), packetOut );
      break;
    }
    case Client::SetFcMemo:
    {
      if( inPacket.data.size() != sizeof( FFXIVARR_IPC_HEADER ) + 104 )
        return;
      const auto* payload = inPacket.data.data() + sizeof( FFXIVARR_IPC_HEADER );
      const auto characterId = player.getCharacterId();
      const auto* text = reinterpret_cast< const char* >( payload );
      if( !std::memchr( text, '\0', 97 ) )
        return;
      if( !fc->hasAuthority( characterId, FreeCompany::Memo ) )
        return;
      auto staged = *fc;
      auto* pStagedDetails = staged.getMemberDetails( characterId );
      if( !pStagedDetails )
        return;
      pStagedDetails->memo.assign( text, strnlen( text, 96 ) );
      if( !fcMgr.dbUpdateFc( staged, fc.get() ) )
        return;
      if( auto* pDetails = fc->getMemberDetails( characterId ) )
        pDetails->memo = std::move( pStagedDetails->memo );
      server.queueForPlayer( player.getCharacterId(), makeFcResult( player, fc->getId(), 0,
        FreeCompanyResultPacket::SetFcMemo, 0, FreeCompanyResultPacket::Execute, fc->getName(), "" ) );
      break;
    }
    case Client::GetFcMemo:
    {
      if( inPacket.data.size() < sizeof( FFXIVARR_IPC_HEADER ) + sizeof( Client::FFXIVIpcGetFcMemo ) )
        return;

      const auto packet = ZoneChannelPacket< Client::FFXIVIpcGetFcMemo >( inPacket );

      if( !fc->getMemberIdList().count( packet.data().CharacterID ) )
        return;

      auto packetOut = makeZonePacket< FFXIVIpcGetFcMemoResult >( player.getId() );
      packetOut->data().CharacterID = packet.data().CharacterID;
      packetOut->data().UIParam = packet.data().UIParam;
      if( auto* pDetails = fc->getMemberDetails( packet.data().CharacterID ) )
      {
        std::memset( packetOut->data().FcMemo, 0, sizeof( packetOut->data().FcMemo ) );
        pDetails->memo.copy( packetOut->data().FcMemo, sizeof( packetOut->data().FcMemo ) - 1 );
      }
      server.queueForPlayer( player.getCharacterId(), packetOut );
      break;
    }
    case Client::GetFcHeader:
    {
      sendHeader();
      break;
    }
    case Client::GetFcParams:
    {
      auto packet = makeZonePacket< FFXIVIpcGetFcParamsResult >( player.getId() );
      auto* params = &packet->data();

      params->CharacterID = player.getCharacterId();
      params->FcPoint = fc->getPoints();
      params->FcCredit = fc->getCredit();
      params->FcCreditAccumu = fc->getCreditAccumulated();
      params->CreateDate = fc->getCreateDate();
      params->CurrentPoint = static_cast< uint32_t >( fc->getPoints() );
      params->Reputation[0] = static_cast< uint32_t >( fc->getGcReputation( 0 ) );
      params->Reputation[1] = static_cast< uint32_t >( fc->getGcReputation( 1 ) );
      params->Reputation[2] = static_cast< uint32_t >( fc->getGcReputation( 2 ) );
      params->FcRank = fc->getRank();

      server.queueForPlayer( player.getCharacterId(), packet );
      break;
    }
    case Client::GetFcHierarchy:
    {
      if( inPacket.data.size() < sizeof( FFXIVARR_IPC_HEADER ) + sizeof( Client::FFXIVIpcGetFcHierarchy ) )
        return;

      const auto inPacketFc = ZoneChannelPacket< Client::FFXIVIpcGetFcHierarchy >( inPacket );

      sendHierarchy( inPacketFc.data().ListType == 1 );
      break;
    }
    case Client::GetFcActivityList:
    {
      static_assert( sizeof( FcActivityList ) == 104, "FcActivityList must match the native 104-byte layout" );
      static_assert( sizeof( FFXIVIpcGetFcActivityListResult ) == 528, "FFXIVIpcGetFcActivityListResult must match the native 528-byte packet" );
      if( inPacket.data.size() < sizeof( FFXIVARR_IPC_HEADER ) + sizeof( Client::FFXIVIpcGetFcActivityList ) )
        return;

      const auto inPacketFc = ZoneChannelPacket< Client::FFXIVIpcGetFcActivityList >( inPacket );

      // Bounds: offset must be a valid page start (0, 5, 10, ..., 195)
      const auto offset = static_cast< size_t >( inPacketFc.data().NextIndex );
      if( offset % 5 != 0 || offset >= 200 )
        return;

      const auto& entries = fc->history.entries;

      auto packetOut = makeZonePacket< FFXIVIpcGetFcActivityListResult >( player.getId() );
      auto* pPacket = &packetOut->data();

      *pPacket = {};
      pPacket->Index = static_cast< uint8_t >( offset );
      pPacket->RequestKey = inPacketFc.data().RequestKey;

      size_t count = 0;
      for( size_t i = offset; i < entries.size() && count < 5; ++i, ++count )
      {
        const auto& entry = entries[ i ];
        auto* pEntry = &pPacket->ActivityList[ count ];

        pEntry->ID = entry.id;
        pEntry->Date = entry.date;
        pEntry->Param = entry.param;
        pEntry->Type = entry.type;
        pEntry->Sex = entry.sex;

        entry.name.copy( pEntry->CharacterName, sizeof( pEntry->CharacterName ) - 1 );
        entry.rank.copy( pEntry->HierarchyName, sizeof( pEntry->HierarchyName ) - 1 );
      }

      pPacket->NextIndex = ( offset + 5 < entries.size() ) ?
                            static_cast< uint16_t >( offset + 5 ) : 0;

      server.queueForPlayer( player.getCharacterId(), packetOut );
      break;
    }
    case Client::BuyFcAction:
    {
      if( inPacket.data.size() != sizeof( FFXIVARR_IPC_HEADER ) + sizeof( FFXIVIpcBuyFcAction ) )
        return;

      FFXIVIpcBuyFcAction request{};
      std::memcpy( &request, inPacket.data.data() + sizeof( FFXIVARR_IPC_HEADER ), sizeof( request ) );
      const auto id = request.ActionId;

      const auto pEvent = player.getEvent( 720996 );
      if( !pEvent || !pEvent->acceptsReturn( 0 ) )
        return;

      if( !fc->hasAuthority( player.getCharacterId(), FreeCompany::CompanyCreditPurchase ) )
        return;

      auto& exdData = Common::Service< Data::ExdData >::ref();
      const auto pAction = exdData.getRow< Excel::CompanyAction >( id );
      const auto pFcRank = exdData.getRow< Excel::FCRank >( fc->getRank() );

      if( !pAction || !pFcRank )
        return;

      const auto& action = pAction->data();
      if( action.Price == 0 || action.UIPriority < 1 || action.UIPriority > 34 )
        return;

      auto staged = *fc;
      addActivity( staged, 27, id );
      if( !World::FcActions::buy( staged, id, action.Price, action.NeedRank,
                                  pFcRank->data().FCActionStockNum ) ||
          !fcMgr.dbUpdateFc( staged ) )
      {
        sendActions();
        sendHeader();
        return;
      }

      *fc = std::move( staged );
      server.queueForPlayer( player.getCharacterId(), makeFcResult( player, fc->getId(), id, FreeCompanyResultPacket::BuyFcAction, 0,
                    FreeCompanyResultPacket::Execute, fc->getName(), "" ) );
      sendActions();
      sendHeader();
      break;
    }
    case Client::FcActionCommand:
    {
      if( inPacket.data.size() != sizeof( FFXIVARR_IPC_HEADER ) + 8 )
        return;

      uint32_t actionId = 0;
      uint8_t slot = 0;
      uint8_t command = 0;
      std::memcpy( &actionId, inPacket.data.data() + sizeof( FFXIVARR_IPC_HEADER ), sizeof( actionId ) );
      std::memcpy( &slot, inPacket.data.data() + sizeof( FFXIVARR_IPC_HEADER ) + 4, sizeof( slot ) );
      std::memcpy( &command, inPacket.data.data() + sizeof( FFXIVARR_IPC_HEADER ) + 5, sizeof( command ) );

      if( !fc->hasAuthority( player.getCharacterId(), command == 1 ? FreeCompany::Discard : FreeCompany::ExecuteAndCancel ) )
        return;

      auto& exdData = Common::Service< Data::ExdData >::ref();
      const auto pFcRank = exdData.getRow< Excel::FCRank >( fc->getRank() );
      if( !pFcRank )
        return;

      auto staged = *fc;
      const auto now = static_cast< uint32_t >( std::time( nullptr ) );
      World::FcActions::expire( staged, now );

      bool ok = false;
      if( command == 2 )
      {
        if( slot < staged.getActionStockArr().size() && staged.getActionStockArr()[ slot ] == actionId )
          ok = World::FcActions::activate( staged, slot, pFcRank->data().FCActionActiveNum, now );
      }
      else if( command == 1 )
      {
        if( slot < staged.getActionStockArr().size() && staged.getActionStockArr()[ slot ] == actionId )
          ok = World::FcActions::discard( staged, slot );
      }
      else if( command == 3 )
      {
        if( slot < staged.getActiveActionIdArr().size() && staged.getActiveActionIdArr()[ slot ] == actionId )
          ok = World::FcActions::cancel( staged, slot );
      }

      addActivity( staged, command == 2 ? 28 : command == 1 ? 32 : 31, actionId );
      if( !ok || !fcMgr.dbUpdateFc( staged ) )
      {
        sendActions();
        return;
      }
      *fc = std::move( staged );
      const auto resultType = command == 2 ? FreeCompanyResultPacket::ExecuteFcAction
                             : command == 1 ? FreeCompanyResultPacket::RemoveFcAction
                                            : FreeCompanyResultPacket::CancelFcAction;
      server.queueForPlayer( player.getCharacterId(), makeFcResult( player, fc->getId(), actionId,
        resultType, 0, FreeCompanyResultPacket::Execute, fc->getName(), "" ) );
      sendActions();
      break;
    }
    case Client::GetFcAction:
    {
      sendActions();
      break;
    }
  }
}

void Sapphire::Network::GameConnection::getFcProfile( const Sapphire::Network::Packets::FFXIVARR_PACKET_RAW& inPacket, Entity::Player& player )
{
  const auto packet = ZoneChannelPacket< Client::FFXIVIpcGetFcProfile >( inPacket );

  auto& server = Common::Service< World::WorldServer >::ref();

  auto resultPacket = makeCompanyProfile( player, packet.data().TargetEntityID, packet.data().TargetCharacterID );

  server.queueForPlayer( player.getCharacterId(), resultPacket );

}