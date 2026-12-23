#include <type_traits>
#include <functional>
#include <map>
#include "xiv_offline/OfflinePartyInternal.h"

#include <Network/CommonNetwork.h>
#include <Network/GamePacket.h>
#include <Network/PacketContainer.h>
#include <Service.h>
#include <Network/PacketDef/Zone/ClientZoneDef.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <Network/CommonActorControl.h>

#include "Manager/LinkshellMgr.h"
#include "Manager/FreeCompanyMgr.h"
#include "Manager/PartyMgr.h"
#include "Manager/PlayerMgr.h"

#include "Network/GameConnection.h"

#include "Actor/Player.h"

#include "Linkshell/Linkshell.h"

#include "Session.h"
#include "WorldServer.h"

using namespace Sapphire::Common;
using namespace Sapphire::Network::Packets;
using namespace Sapphire::Network::Packets::WorldPackets::Server;
using namespace Sapphire::Network::Packets::WorldPackets::Client;
using namespace Sapphire::Network::Packets::WorldPackets;
using namespace Sapphire::Network::ActorControl;
using namespace Sapphire::World::Manager;

void Sapphire::Network::GameConnection::getCommonlistDetailHandler( const Packets::FFXIVARR_PACKET_RAW& inPacket, Entity::Player& player )
{
  const auto packet = ZoneChannelPacket< Client::FFXIVIpcGetCommonlistDetail >( inPacket );
  auto& data = packet.data();

  auto& playerMgr = Common::Service< World::Manager::PlayerMgr >::ref();
  auto& fcMgr = Common::Service< World::Manager::FreeCompanyMgr >::ref();

  Entity::PlayerPtr pPlayer;
  FreeCompanyPtr pCompany;

  if( ( data.DetailCharacterID >> 48 ) == 0x7ffc )
  {
    pCompany = fcMgr.getPlayerFreeCompany( player.getCharacterId() );
    if( pCompany )
      pPlayer = fcMgr.activeCompanion( player, *pCompany, data.DetailCharacterID );
  }
  else if( ( data.DetailCharacterID >> 48 ) == 0x7fff )
  {
    // party temporary character id
    const auto rosterIt = World::OfflinePartyDetail::rosters.find( player.getCharacterId() );
    if( rosterIt == World::OfflinePartyDetail::rosters.end() )
      return;

    auto& roster = rosterIt->second;
    auto pOwner = roster.pOwner.lock();
    if( !pOwner || pOwner.get() != &player || !roster.party || roster.party != player.getPartyId() )
      return;

    if( roster.guestsActive )
      return;

    const auto slot = data.DetailCharacterID - 0x7fff000000000001ULL;
    if( slot >= roster.companions.size() )
      return;

    auto& companion = roster.companions[ slot ];
    if( !companion.pActor || companion.pActor->getCharacterId() != data.DetailCharacterID ||
        companion.pActor->getPartyId() != roster.party || companion.departureUntil )
      return;

    pPlayer = companion.pActor;
    pCompany = fcMgr.companionCompany( player, pPlayer->getId() );
  }
  else
  {
    pPlayer = playerMgr.getPlayer( data.DetailCharacterID );
    pCompany = fcMgr.getPlayerFreeCompany( data.DetailCharacterID );
  }

  if( !pPlayer )
    return;

  auto resultPacket = makeZonePacket< FFXIVIpcGetCommonlistDetailResult >( player.getId() );

  resultPacket->data().ListType = data.ListType;
  resultPacket->data().CommunityID = data.CommunityID;
  resultPacket->data().DetailCharacterID = data.DetailCharacterID;
  if( pCompany && pCompany->getFcStatus() == Common::FreeCompanyStatus::Normal )
  {
    pCompany->getName().copy( resultPacket->data().FreeCompanyName, sizeof( resultPacket->data().FreeCompanyName ) - 1 );
    resultPacket->data().CrestID = pCompany->getCrest();
  }

  resultPacket->data().GrandCompanyRank[ 0 ] = pPlayer->getGcRankArray()[0];
  resultPacket->data().GrandCompanyRank[ 1 ] = pPlayer->getGcRankArray()[1];
  resultPacket->data().GrandCompanyRank[ 2 ] = pPlayer->getGcRankArray()[2];
  strcpy( resultPacket->data().SearchComment, pPlayer->getSearchMessage() );
  resultPacket->data().SelectClassID = pPlayer->getSearchSelectClass(); // this is probably unused in retail

  // serialize class data to packet
  auto classArrayLen = sizeof( resultPacket->data().ClassData ) / sizeof( resultPacket->data().ClassData[ 0 ] ); 
  for( size_t i = 1; i < classArrayLen; ++i )
  {
    resultPacket->data().ClassData[ i-1 ].id = static_cast< uint16_t >( i );
    resultPacket->data().ClassData[ i-1 ].level = static_cast< uint16_t >( pPlayer->getLevelForClass( static_cast< Common::ClassJob >( i ) ) );
  }

  queueOutPacket( resultPacket );
}

void Sapphire::Network::GameConnection::getCommonlistHandler( const Packets::FFXIVARR_PACKET_RAW& inPacket,
                                                              Entity::Player& player )
{
  // TODO: possibly move lambda func to util
  auto& server = Common::Service< World::WorldServer >::ref();
  auto& playerMgr = Common::Service< World::Manager::PlayerMgr >::ref();
  const size_t itemsPerPage = 10;
  std::map< uint64_t, Entity::PlayerPtr > offlineMembers;

  // this func paginates any commonlist entry, associating them with online player data and hierarchy ID (optional)
  auto generateEntries = [ & ]( const auto& idVec, size_t offset, const std::vector< Common::HierarchyData >& hierarchyVec,
                                  const std::function< std::string( uint64_t ) >& nameResolver = {} ) -> std::vector< PlayerEntry >
  {
    std::vector< PlayerEntry > entries;

    for( size_t i = offset; i < offset + itemsPerPage; ++i )
    {
      if( idVec.size() <= i )
      {
        break;
      }

      auto id = idVec[ i ];
      if( id == 0 )
        continue;

      auto pPlayer = playerMgr.findPlayer( id );
      bool isOfflineMember = false;
      if( !pPlayer && !offlineMembers.empty() )
      {
        const auto offlineIt = offlineMembers.find( id );
        if( offlineIt != offlineMembers.end() )
        {
          pPlayer = offlineIt->second;
          isOfflineMember = true;
        }
      }

      PlayerEntry entry{};
      memset( &entry, 0, sizeof( PlayerEntry ) );
      bool isConnected = pPlayer && ( pPlayer->isConnected() || isOfflineMember );

      if( isConnected )
      {
        entry.TerritoryType = pPlayer->getTerritoryTypeId();
        entry.TerritoryID = pPlayer->getTerritoryId();

        entry.CurrentClassID = static_cast< uint8_t >( pPlayer->getClass() );
        entry.SelectClassID = static_cast< uint8_t >( pPlayer->getSearchSelectClass() );

        entry.CurrentLevel = pPlayer->getLevel();
        entry.SelectLevel = pPlayer->getLevel();
        entry.Identity = pPlayer->getGender();

        // GC icon
        entry.GrandCompanyID = pPlayer->getGc();
        // client language J = 0, E = 1, D = 2, F = 3
        entry.Region = 1;
        // user language settings flag J = 1, E = 2, D = 4, F = 8
        entry.SelectRegion = pPlayer->getSearchSelectRegion();
        entry.OnlineStatus = pPlayer->getOnlineStatusMask() | pPlayer->getOnlineStatusCustomMask();

        auto& fcMgr = Common::Service< FreeCompanyMgr >::ref();
        auto company = isOfflineMember ? fcMgr.companionCompany( player, pPlayer->getId() )
                                       : fcMgr.getPlayerFreeCompany( pPlayer->getCharacterId() );
        if( company && company->getFcStatus() == Common::FreeCompanyStatus::Normal )
          company->getTag().copy( entry.FcTag, sizeof( entry.FcTag ) - 1 );
      }

      if( pPlayer )
      {
        entry.CharacterID = isOfflineMember && std::is_same_v< std::decay_t< decltype( id ) >, uint64_t >
                              ? id : pPlayer->getCharacterId();
        strcpy( entry.CharacterName, pPlayer->getName().c_str() );
      }
      else if constexpr( std::is_same_v< std::decay_t< decltype( id ) >, uint64_t > )
      {
        entry.CharacterID = id;
        const auto playerName = nameResolver ? nameResolver( id ) : playerMgr.getPlayerNameFromDb( id, true );
        playerName.copy( entry.CharacterName, sizeof( entry.CharacterName ) - 1 );
      }
      else
      {
        continue;
      }

      if( !hierarchyVec.empty() )
      {
        auto hierarchy = hierarchyVec[ i ];

        entry.Timestamp = hierarchy.data.dateAdded;
        entry.HierarchyStatus = hierarchy.data.status;
        entry.HierarchyType = hierarchy.data.type;
        entry.HierarchyGroup = hierarchy.data.group;
        entry.IsDeleted = hierarchy.data.unavailable;
      }

      entries.emplace_back( entry );
    }
    
    return entries;
  };

  const auto packet = ZoneChannelPacket< Client::FFXIVIpcGetCommonlist >( inPacket );
  auto& data = packet.data();

  auto listPacket = makeZonePacket< FFXIVIpcGetCommonlistResult >( player.getId() );
  listPacket->data().ListType = data.ListType;
  listPacket->data().RequestKey = data.RequestKey;
  listPacket->data().RequestParam = data.RequestParam;
  memset( listPacket->data().entries, 0, sizeof( listPacket->data().entries ) );

  std::vector< PlayerEntry > page;
  int offset = data.NextIndex;
  bool isLast = false;

  if( data.ListType == 0x02 )
  { // party list

    // disable pagination
    offset = 0;
    isLast = true;

    
    if( player.getPartyId() != 0 )
    {
      auto& partyMgr = Common::Service< World::Manager::PartyMgr >::ref();
      // send party members
      auto pParty = partyMgr.getParty( player.getPartyId() );
      if( !pParty )
        return;

      if( const auto rosterIt = World::OfflinePartyDetail::rosters.find( player.getCharacterId() );
          rosterIt != World::OfflinePartyDetail::rosters.end() && rosterIt->second.pOwner.lock().get() == &player &&
          rosterIt->second.party == player.getPartyId() )
      {
        for( const auto& companion : rosterIt->second.companions )
        {
          if( companion.pActor && !companion.departureUntil && companion.pActor->getPartyId() == player.getPartyId() )
            offlineMembers[ companion.pActor->getId() ] = companion.pActor;
        }
      }
      
      std::vector< Common::HierarchyData > hierarchyData;

      for( const auto& id : pParty->MemberId )
      {
        Common::HierarchyData hierarchy{};
        if( pParty->LeaderId == id )
          hierarchy.data.status = Hierarchy::MASTER;

        hierarchyData.emplace_back( hierarchy );
      }

      page = generateEntries( pParty->MemberId, offset, hierarchyData );
      // ensure first entry is the player requesting packet
      for( size_t i = 0; i < page.size(); ++i )
      {
        if( page[ i ].CharacterID == player.getCharacterId() )
        {
          std::swap( page[ 0 ], page[ i ] );
          break;
        }
      }
    }
    else
    {
      std::vector< uint32_t > soloParty = { player.getId() };
      page = generateEntries( soloParty, offset, {} );
    }
  }
  else if( data.ListType == 0x0b )
  { // friend list
    auto& friendList = player.getFriendListId();
    auto& friendListData = player.getFriendListData();

    std::vector< Common::HierarchyData > hierarchyData( friendListData.begin(), friendListData.end() );

    page = generateEntries( friendList, offset, hierarchyData );
  }
  else if( data.ListType == 0x0c )
  { // linkshell
    auto& lsMgr = Common::Service< LinkshellMgr >::ref();

    auto lsId = data.CommunityID;

    auto lsPtr = lsMgr.getLinkshellById( lsId );
    if( lsPtr )
    {
      auto& memberSet = lsPtr->getMemberIdList();
      auto& inviteSet = lsPtr->getInviteIdList();

      std::vector< uint64_t > memberVec;
      std::vector< Common::HierarchyData > hierarchyData;
      std::copy( memberSet.begin(), memberSet.end(), std::back_inserter( memberVec ) );
      std::copy( inviteSet.begin(), inviteSet.end(), std::back_inserter( memberVec ) );

      for( const auto& id : memberVec )
      {
        Common::HierarchyData hierarchy{};
        if( lsPtr->getMasterId() == id )
        {
          hierarchy.data.type = Ls::LinkshellHierarchy::Master;
          hierarchy.u32.rawId |= 1ul << 11;
        }
        else if( lsPtr->getLeaderIdList().count( id ) )
        {
          hierarchy.data.type = Ls::LinkshellHierarchy::Leader;
          hierarchy.u32.rawId |= 1ul << 11;
        }
        else if( lsPtr->getInviteIdList().count( id ) )
        {
          hierarchy.data.type = Ls::LinkshellHierarchy::Invite;
        }
        else
        {
          hierarchy.data.type = Ls::LinkshellHierarchy::Member;
          hierarchy.u32.rawId |= 1ul << 11;
        }
          
        hierarchyData.push_back( hierarchy );
      }

      page = generateEntries( memberVec, offset, hierarchyData );
    }
  }
  else if( data.ListType == 0x0d || data.ListType == 0x0f || data.ListType == 0x10 )
  { // free company list
    auto& fcMgr = Common::Service< World::Manager::FreeCompanyMgr >::ref();

    auto fc = fcMgr.getPlayerFreeCompany( player.getCharacterId() );
    if( fc && fc->getFcStatus() == Common::FreeCompanyStatus::Normal &&
        ( !data.CommunityID || data.CommunityID == fc->getId() ) )
    {
      listPacket->data().CommunityID = fc->getId();

      const auto& ids = fc->getMemberIdList();
      // 0x0d: full roster, 0x0f: online only (all params), 0x10: offline only
      const bool onlineOnly = data.ListType == 0x0f;
      const bool offlineOnly = data.ListType == 0x10;
      std::vector< uint64_t > memberIds;
      std::vector< Common::HierarchyData > hierarchyData;
      memberIds.reserve( ids.size() );
      hierarchyData.reserve( ids.size() );
      for( auto memberId : ids )
      {
        if( auto pMember = fcMgr.activeCompanion( player, *fc, memberId ) )
        {
          offlineMembers[ memberId ] = pMember;
          if( offlineOnly )
            continue;
        }
        else if( onlineOnly || offlineOnly )
        {
          auto pPlayer = playerMgr.findPlayer( memberId );
          const bool online = pPlayer && pPlayer->isConnected();
          if( onlineOnly ? !online : online )
            continue;
        }

        memberIds.push_back( memberId );
        Common::HierarchyData hierarchy{};
        hierarchy.data.type = fc->getHierarchyType( memberId );
        hierarchyData.emplace_back( hierarchy );
      }

      isLast = offset + itemsPerPage >= memberIds.size();
      page = generateEntries( memberIds, offset, hierarchyData,
        [ & ]( uint64_t memberId ){ return FreeCompanyMgr::memberName( *fc, memberId ); } );

      // HierarchyType is getHierarchyType( id ) << 4 in the FC output; shift here
      // on the uint8_t entry field to avoid bitfield truncation of hierarchy.data.type.
      for( auto& entry : page )
      {
        entry.HierarchyType = static_cast< uint8_t >( entry.HierarchyType << 4 );
        // Online rows encode the current territory in the high word of the last-seen field.
        entry.Timestamp = entry.TerritoryType
                            ? 0x80000000u | ( static_cast< uint32_t >( entry.TerritoryType ) << 16 )
                            : fc->getMemberLastLogout( entry.CharacterID );

        // FC list only: online rows must carry the Online status bit, offline rows none.
        constexpr uint64_t onlineBit = 1ull << static_cast< uint8_t >( Common::OnlineStatus::Online );
        constexpr uint64_t offlineBit = 1ull << static_cast< uint8_t >( Common::OnlineStatus::Offline );
        if( entry.TerritoryType )
          entry.OnlineStatus = ( entry.OnlineStatus | onlineBit ) & ~offlineBit;
        else
          entry.OnlineStatus = 0;
      }
    }
  }
  else if( data.ListType == 0x0e )
  { // player search result
    auto queryPlayers = player.getLastPcSearchResult();
    page = generateEntries( queryPlayers, offset, {} );
  }

  // if we didn't manually terminate pagination (party, etc), check if we need to do so
  if( !isLast )
    isLast = page.empty();

  memcpy( &listPacket->data().entries[ 0 ], page.data(), sizeof( PlayerEntry ) * page.size() );

  listPacket->data().Index = offset;
  listPacket->data().NextIndex = isLast ? 0 : data.NextIndex + itemsPerPage;

  queueOutPacket( listPacket );
}