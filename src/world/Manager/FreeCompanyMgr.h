#pragma once

#include <memory>
#include <map>
#include <unordered_set>
#include <vector>
#include "ForwardsZone.h"
#include "FreeCompany/FreeCompany.h"
#include "Notifications/Forwards.h"

namespace Sapphire::World::Manager
{



  class FreeCompanyMgr
  {
  private:
    std::unordered_map< uint64_t, FreeCompanyPtr > m_fcIdMap;
    std::unordered_map< std::string, FreeCompanyPtr > m_fcNameMap;

    /*! map used for easy lookup of char id to fc id */
    std::unordered_map< uint64_t, uint64_t > m_charaIdToFcIdMap;

    uint64_t m_maxFcId{ 0 };
    std::unordered_set< const Session* > m_onlineSessions;

  public:

    FreeCompanyMgr() = default;

    // initialize all fcs from db to memory
    bool loadFreeCompanies();
    void writeFreeCompany( uint64_t fcId );

    // create new fc entry and insert into db
    FreeCompanyPtr createFreeCompany( const std::string& name, const std::string& tag, Entity::Player& player );

    bool renameFreeCompany( uint64_t fcId, const std::string& name, const std::string& tag, Entity::Player& player );

    static uint64_t companionId( uint64_t fcId, size_t zeroBasedSlot );
    static std::string memberName( const FreeCompany& fc, uint64_t memberId );
    bool inviteCompanion( Entity::Player& owner, const std::string& name, bool petition );
    FreeCompanyPtr companionCompany( const Entity::Player& owner, uint32_t entityId );
    Entity::PlayerPtr activeCompanion( Entity::Player& viewer, const FreeCompany& fc, uint64_t memberId );
    void noteCompanionLogout( const Entity::Player& owner, uint32_t actorEntityId );
    uint16_t onlineMemberCount( Entity::Player& viewer, const FreeCompany& fc );
    bool submit( Entity::Player& founder );
    bool requestInvite( Entity::Player& master, Entity::Player& target, bool petition );
    bool answerInvite( Entity::Player& master, Entity::Player& target, bool petition, bool accept );
    bool disband( Entity::Player& master );
    bool remove( Entity::Player& actor, uint64_t memberId );
    bool command( Entity::Player& player, const std::string& message );

    void sendFcInviteList( Entity::Player& player );
    void sendFcStatus( Entity::Player& player );

    void sendFreeCompanyStatus( Entity::Player& player );

    bool dbUpdateFc( const FreeCompany& fc, const FreeCompany* previous = nullptr );
    std::vector< FreeCompanyPtr > dbSelectFcsAll();
    std::vector< FreeCompany::FcMember > dbSelectMembersByFc( uint64_t fcId );

    // get fc associated with player
    FreeCompanyPtr getPlayerFreeCompany( uint64_t characterId );
    FreeCompanyPtr getFreeCompanyById( uint64_t fcId );
    FreeCompanyPtr getFreeCompanyByName( const std::string& name );

    void onFcLogin( const Notifications::PlayerLoggedIn& event );
    void onFcLogout( const Notifications::PlayerLoggedOut& event );

  private:
    struct PendingInvite
    {
      uint64_t masterId;
      uint64_t fcId;
      bool petition;
      uint64_t expiry;
    };

    /*! pending fc invites/petitions, keyed by target character id */
    std::unordered_map< uint64_t, PendingInvite > m_pendingInvites;

    bool validatePetition( const std::string& name, const std::string& tag, Entity::Player& founder );
    bool addMember( uint64_t fcId, uint64_t memberId );
    bool validCompanyText( const std::string& name, const std::string& tag );
    bool sign( Entity::Player& founder, uint64_t signerId, const std::string& signerName );
    bool recruit( Entity::Player& master, uint64_t id, const std::string& name );
    void purgeInvitesForFc( uint64_t fcId );
    void purgeInvitesByMaster( uint64_t masterId );
    void refreshMembers( FreeCompany& fc );

  };

}
