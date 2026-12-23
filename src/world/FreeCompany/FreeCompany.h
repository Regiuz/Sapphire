#pragma once

#include <Common.h>
#include "CompanyRanks.h"
#include "CompanyHistory.h"
#include <set>
#include <string>
#include <array>
#include <optional>
#include <unordered_map>

namespace Sapphire
{

  class FreeCompany
  {
  public:
    enum Authority : uint8_t
    {
      Profile = 0, RankSettings = 2, Promotion = 8, Board = 9, Memo = 11, CompanyCreditPurchase = 12, ExecuteAndCancel = 13, Discard = 14
    };

    bool hasAuthority( uint64_t characterId, Authority bit ) const
    {
      const auto* member = getMemberDetails( characterId );
      if( !member )
        return false;
      if( characterId == m_masterCharacterId )
        return true;
      if( !member->hierarchyId || !m_ranks.exists( member->hierarchyId ) )
        return false;
      const auto& permissions = m_ranks.rows[ member->hierarchyId ].permissions;
      return ( permissions[ bit / 8 ] & ( 1 << ( bit % 8 ) ) ) != 0;
    }

    bool canAssignRank( uint64_t actor, uint64_t target, uint8_t rank ) const
    {
      if( actor == target )
        return false;

      const auto* actorMember = getMemberDetails( actor );
      const auto* targetMember = getMemberDetails( target );
      if( !actorMember || !targetMember )
        return false;

      if( rank == 0 || !m_ranks.exists( rank ) )
        return false;

      if( actor == m_masterCharacterId )
        return true;

      if( target == m_masterCharacterId )
        return false;

      if( !hasAuthority( actor, Promotion ) )
        return false;

      if( !m_ranks.exists( actorMember->hierarchyId ) || !m_ranks.exists( targetMember->hierarchyId ) )
        return false;

      const auto& actorRank = m_ranks.rows[ actorMember->hierarchyId ];
      const auto& targetRank = m_ranks.rows[ targetMember->hierarchyId ];
      const auto& newRank = m_ranks.rows[ rank ];

      if( targetRank.sort <= actorRank.sort || newRank.sort <= actorRank.sort )
        return false;

      for( uint8_t i = 0; i < actorRank.permissions.size(); ++i )
      {
        if( newRank.permissions[ i ] & ~actorRank.permissions[ i ] )
          return false;
      }

      return true;
    }

    bool canEditRanks( uint64_t actor, const FreeCompany& after ) const
    {
      if( !getMemberDetails( actor ) || !after.m_ranks.valid() )
        return false;
      if( actor == m_masterCharacterId )
        return true;
      if( !hasAuthority( actor, RankSettings ) )
        return false;
      const auto& myRow = m_ranks.rows[ getMemberDetails( actor )->hierarchyId ];
      if( after.m_ranks.rows[ getMemberDetails( actor )->hierarchyId ].sort != myRow.sort )
        return false;
      for( uint8_t id = 0; id < CompanyRanks::RankCount; id++ )
      {
        const auto& a = m_ranks.rows[ id ];
        const auto& b = after.m_ranks.rows[ id ];
        if( a.name == b.name && a.sort == b.sort && a.permissions == b.permissions )
          continue;
        // Unused entries sort last. Never move a lower rank across the editor.
        if( a.sort <= myRow.sort || b.sort <= myRow.sort )
          return false;
        for( size_t i = 0; i < a.permissions.size(); i++ )
          if( b.permissions[ i ] & ~a.permissions[ i ] & ~myRow.permissions[ i ] )
            return false;
        if( m_ranks.exists( id ) && !after.m_ranks.exists( id ) )
        {
          for( const auto& [ memberId, member ] : m_memberDetails )
            if( member.hierarchyId == id && !canAssignRank( actor, memberId, 2 ) )
              return false;
        }
      }
      return true;
    }

    CompanyHistory history;

    struct FcMember
    {
      uint64_t characterId;
      uint8_t hierarchyId;
      uint32_t lastLogout;
      std::string memo{};
    };
  private:
    /*! unique ID of the fc */
    uint64_t m_id{};
    /*! ID of the master character */
    CompanyRanks m_ranks;
    uint64_t m_masterCharacterId{};
    // Companion slots belong to the founding roster, even after a change of master.
    uint64_t m_rosterOwnerId{};
    std::string m_masterCharacterName;
    /*! Name of the fc */
    std::string m_name;
    /*! Tag of the fc */
    std::string m_tag;
    /*! Fc Credit info */
    uint64_t m_credit{};
    uint64_t m_creditAccumulated{};
    /*! Rank of the fc */
    uint8_t m_rank{};
    /*! Points of the fc */
    uint64_t m_points{};
    /*! Crest of the fc */
    uint64_t m_crest{};
    /*! Creation timestamp of the fc */
    uint32_t m_createDate{};
    /*! Current grand company of the fc */
    uint8_t m_gc{};
    /*! Grand company reputation array */
    std::array< uint64_t, 3 > m_gcReputation{};
    /*! Status of the Company, Common::FreeCompanyStatus */
    Common::FreeCompanyStatus m_status{};
    /*! Fc board text */
    std::string m_fcBoard;
    /*! Fc Motto text */
    uint16_t m_activity = 0;
    uint16_t m_role = 0;
    uint8_t m_activeTime = 0;
    uint8_t m_joinRequest = 0;
    std::string m_fcMotto;
    /*! Fc Version, unsure what this is used for */
    uint32_t m_fcVersion{};
    /*! List of active actions */
    std::array< uint64_t, 3 > m_activeActionId{};
    /*! List of remaining action times */
    std::array< uint64_t, 3 > m_activeActionTimeLeft{};
    /*! List of actions in stock */
    std::array< uint64_t, 15 > m_actionStock{};

    /*! ID list of all members */
    std::set< uint64_t > m_memberIds;
    /*! list of IDs of pending character invites */
    std::set< uint64_t > m_inviteIds;
    /*! chat channel ID associated with fc */
    uint64_t m_chatChannelId{};
    /*! pending invites, not yet accepted or declined */
    std::set< uint64_t > m_pendingInviteIds;

    /*! member details such as hierarchy mapping */
    std::unordered_map< uint64_t, FcMember > m_memberDetails;


  public:
    FreeCompany( uint64_t id,
                 std::string name,
                 std::string tag,
                 uint64_t masterId,
                 uint64_t chatChannelId,
                 std::optional< uint64_t > rosterOwnerId = std::nullopt );

    uint64_t getId() const;

    const std::string& getName() const;
    void setName( std::string name );

    const std::string& getTag() const;
    void setTag( std::string tag );

    bool removeRank( uint8_t rank )
    {
      if( !m_ranks.remove( rank ) )
        return false;
      for( auto& entry : m_memberDetails )
        if( entry.second.hierarchyId == rank )
          entry.second.hierarchyId = 2;
      return true;
    }
    CompanyRanks& ranks() { return m_ranks; }
    const CompanyRanks& ranks() const { return m_ranks; }
    const std::array< uint64_t, 3 >& getGcReputationArr() const { return m_gcReputation; }
    std::array< uint64_t, 3 >& getActiveActionIdArr() { return m_activeActionId; }
    std::array< uint64_t, 3 >& getActiveActionTimeLeftArr() { return m_activeActionTimeLeft; }
    std::array< uint64_t, 15 >& getActionStockArr() { return m_actionStock; }
    void setGcReputationArr( const std::array< uint64_t, 3 >& val ) { m_gcReputation = val; }
    uint64_t getMasterId() const;
    uint64_t getRosterOwnerId() const { return m_rosterOwnerId; }
    uint8_t getHierarchyType( uint64_t characterId ) const;
    void setMasterId( uint64_t masterId );

    uint64_t getCredit() const;
    void setCredit( uint64_t credit );

    uint64_t getCreditAccumulated() const;
    void setCreditAccumulated( uint64_t credit );

    uint8_t getRank() const;
    void setRank( uint8_t );

    uint64_t getPoints() const;
    void setPoints( uint64_t points );

    uint64_t getCrest() const;
    void setCrest( uint64_t crest );

    uint32_t getCreateDate() const;
    void setCreateDate( uint32_t createDate );

    uint8_t getGrandCompany() const;
    void setGrandCompany( uint8_t gcIndex );

    uint64_t getGcReputation( uint8_t gcIndex ) const;
    void setGcReputation( uint8_t gcIndex, uint64_t reputation );

    Common::FreeCompanyStatus getFcStatus() const;
    void setFcStatus( Common::FreeCompanyStatus status );

    const std::string& getFcBoard() const;
    void setFcBoard( const std::string& board );

    uint16_t getActivity() const { return m_activity; }
    void setActivity( uint16_t val ) { m_activity = val; }
    uint16_t getRole() const { return m_role; }
    void setRole( uint16_t val ) { m_role = val; }
    uint8_t getActiveTime() const { return m_activeTime; }
    void setActiveTime( uint8_t val ) { m_activeTime = val; }
    uint8_t getJoinRequest() const { return m_joinRequest; }
    void setJoinRequest( uint8_t val ) { m_joinRequest = val; }
    const std::string& getFcMotto() const;
    void setFcMotto( const std::string& motto );

    uint32_t getFcVersion() const;
    void setFcVersion( uint32_t version );

    const std::array< uint64_t, 3 >& getActiveActionIdArr() const;
    const std::array< uint64_t, 3 >& getActiveActionTimeLeftArr() const;
    const std::array< uint64_t, 15 >& getActionStockArr() const;

    const std::set< uint64_t >& getMemberIdList() const;
    std::set< uint64_t >& getMemberIdList();

    const std::set< uint64_t >& getInviteIdList() const;
    std::set< uint64_t >& getInviteIdList();

    uint64_t getChatChannel() const;
    void setChatChannel( uint64_t chatChannelId );

    void addMember( uint64_t memberId, uint8_t hierarchyId, uint32_t lastLogout );
    void removeMember( uint64_t memberId );
    uint32_t getMemberLastLogout( uint64_t characterId ) const;
    const auto& getMembers() const { return m_memberDetails; }
    const FcMember* getMemberDetails( uint64_t memberId ) const
    {
      auto it = m_memberDetails.find( memberId );
      return it != m_memberDetails.end() ? &it->second : nullptr;
    }
    FcMember* getMemberDetails( uint64_t memberId )
    {
      auto it = m_memberDetails.find( memberId );
      return it != m_memberDetails.end() ? &it->second : nullptr;
    }

  };

}