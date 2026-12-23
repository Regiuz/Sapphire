#include "Cactpot.h"
#include "OfflineMode.h"
#include "FreeCompany/FcBonuses.h"

#include <Actor/Player.h>
#include "Manager/EventMgr.h"
#include <Util/UtilMath.h>
#include "Network/PacketWrappers/ActorControlSelfPacket.h"
#include <Network/CommonActorControl.h>
#include "WorldServer.h"
#include <Network/Util/PacketUtil.h>
#include <mutex>

#include <algorithm>
#include <ctime>
#include <random>
#include <sstream>
#include <vector>

namespace Sapphire::World::Cactpot
{
  namespace
  {
    std::mutex ticketMutex;
    constexpr uint16_t TerritoryId = 144;
    constexpr uint32_t QuestId = 66024;
    constexpr uint32_t MgpCap = 9999999;
    constexpr uint32_t Prices[ 3 ] = { 100, 200, 300 };

    bool isIdle( Entity::Player& player )
    {
      return player.isConnected() && player.isLoadingComplete() && player.isAlive() && !player.isInCombat() &&
             !player.isOccupiedByEvent() && !player.hasCondition( Common::PlayerCondition::BetweenAreas ) &&
             !player.hasCondition( Common::PlayerCondition::BoundByDuty );
    }

    void sendChat( Entity::Player& player, const std::string& msg )
    {
      Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage, msg );
    }

    uint32_t currentDay()
    {
      // day key that rolls over at 15:00 UTC
      return static_cast< uint32_t >( ( std::time( nullptr ) - 15 * 3600 ) / 86400 );
    }

    bool parseStrictInt( std::istringstream& ss, int& out )
    {
      std::string t;
      if( !( ss >> t ) || t.empty() || t.size() > 3 )
        return false;
      if( !std::all_of( t.begin(), t.end(), []( char c ) { return c >= '0' && c <= '9'; } ) )
        return false;
      out = std::stoi( t );
      return true;
    }

    void sendGuide( Entity::Player& player )
    {
      sendChat( player, "Cactpot: !cactpot buy | !cactpot pick <1-9> | !cactpot line <1-8>" );
      sendChat( player,
                "Lines: 1-3 rows, 4-6 columns, 7 down-right, 8 down-left. 3 tickets per day (100/200/300 MGP)." );
    }

    void sendBoard( Entity::Player& player, const Ticket& ticket )
    {
      const auto s = ticket.show();
      sendChat( player, "Board: " + s.substr( 0, 3 ) + " / " + s.substr( 3, 3 ) + " / " + s.substr( 6 ) );
      sendChat( player, Ticket::popcount( ticket.mask ) == 4
                            ? "Choose !cactpot line 1-8."
                            : "Use !cactpot pick 1-9. Positions run left to right from the top." );
    }

    bool atBroker( Entity::Player& player )
    {
      auto event = player.getEvent( BrokerId );
      if( !event || static_cast< uint32_t >( event->getActorId() ) != 5126537 )
        return false;
      if( !player.isConnected() || !player.isLoadingComplete() || !player.isAlive() || player.isInCombat() ||
          player.hasCondition( Common::PlayerCondition::BetweenAreas ) ||
          player.hasCondition( Common::PlayerCondition::BoundByDuty ) )
        return false;
      if( player.getTerritoryTypeId() != TerritoryId )
        return false;
      if( !player.isQuestCompleted( QuestId ) )
        return false;
      static const Common::Vector3 brokerPos{ -49.28f, 1.602f, 22.22f };
      return Common::Util::distance( player.getPos(), brokerPos ) <= 5.0f;
    }

    bool buyTicket( Entity::Player& player, Ticket& ticket )
    {
      const auto day = currentDay();

      if( ticket.day < day && !ticket.active() )
      {
        ticket.day = day;
        ticket.used = 0;
      }
      if( ticket.used >= 3 )
      {
        sendChat( player, "You already bought 3 tickets today." );
        return false;
      }
      if( ticket.active() )
      {
        sendChat( player, "Finish your current ticket first (!cactpot line <1-8>)." );
        return false;
      }

      const auto balance = player.getCurrency( Common::CurrencyType::Mgp );
      const auto price = Prices[ ticket.used ];
      if( balance < price )
      {
        sendChat( player, "Not enough MGP (need " + std::to_string( price ) + ")." );
        return false;
      }

      static std::mt19937 rng{ std::random_device{}() };
      if( !ticket.buy( day, rng ) || !save( player, ticket, balance - price ) )
      {
        sendChat( player, "Ticket purchase failed." );
        return false;
      }

      sendChat( player, "Ticket purchased for " + std::to_string( price ) + " MGP." );
      return true;
    }

    bool award( Entity::Player& player, Ticket& ticket, int line, uint32_t& added )
    {
      const auto reward = ticket.finish( line );
      if( reward < 0 )
        return false;

      const auto balance = player.getCurrency( Common::CurrencyType::Mgp );
      const auto boosted = FcBonuses::increase( reward, FcBonuses::value( player, FcBonuses::Family::Mgp ) );
      added = balance >= MgpCap ? 0u : std::min( boosted, MgpCap - balance );
      return save( player, ticket, balance + added );
    }

    void sendOrder( Entity::Player& player, uint32_t order, uint32_t a, uint32_t b, uint32_t c )
    {
      auto packet = Network::Packets::WorldPackets::Server::makeActorControlSelf(
          player.getId(), Network::ActorControl::DirectorUpdate, BrokerId, order, a, b, c );
      Common::Service< World::WorldServer >::ref().queueForPlayer( player.getCharacterId(), packet );
    }

    void installPurchase( Entity::Player& player, Ticket expected, uint32_t price )
    {
      player.getEvent( BrokerId )
          ->setSceneYieldCallback(
              [ expected, price,
                consumed = false ]( Entity::Player& player, uint8_t request,
                                    const std::vector< uint32_t >& args ) mutable -> std::vector< uint32_t >
              {
                if( consumed || request != 5 || !args.empty() || !atBroker( player ) )
                  return {};
                std::lock_guard< std::mutex > lock( ticketMutex );
                Ticket ticket;
                if( !load( player, ticket ) )
                  return {};
                if( ticket.day != expected.day || ticket.used != expected.used || ticket.board != expected.board ||
                    ticket.mask != expected.mask )
                  return {};
                if( !ticket.active() )
                {
                  if( ticket.day == currentDay() && ticket.used >= 3 )
                    return {};
                  if( price != Prices[ ticket.day == currentDay() ? ticket.used : 0 ] )
                    return {};
                  if( !buyTicket( player, ticket ) )
                    return {};
                }
                consumed = true;
                for( uint32_t i = 0; i < 9; ++i )
                {
                  if( ticket.visible( i ) )
                  {
                    uint32_t x = i % 3;
                    uint32_t y = i / 3;
                    std::vector< uint32_t > result = { ticket.used, x, y, ticket.digit( i ) };
                    const auto bonus = FcBonuses::value( player, FcBonuses::Family::Mgp );
                    for( const auto prize : Ticket::PRIZES )
                      result.push_back( FcBonuses::increase( prize, bonus ) );
                    return result;
                  }
                }
                return {};
              } );
    }

    void prompt( Entity::Player& player )
    {
      auto& mgr = Common::Service< Manager::EventMgr >::ref();

      Ticket t;
      std::lock_guard< std::mutex > lock( ticketMutex );
      if( !load( player, t ) || t.day > currentDay() )
        return;
      const auto used = t.day == currentDay() ? t.used : 0;
      if( !t.active() && used >= 3 )
      {
        mgr.playScene( player, BrokerId, 0, 0, std::vector< uint32_t >{ 18 } );
        return;
      }

      const auto balance = player.getCurrency( Common::CurrencyType::Mgp );
      const auto price = t.active() ? 0u : Prices[ used ];
      if( balance < price )
      {
        mgr.playScene( player, BrokerId, 0, 0, std::vector< uint32_t >{ 17, price } );
        return;
      }

      mgr.playScene( player, BrokerId, 0, 0, std::vector< uint32_t >{ 16, price, balance } );
      installPurchase( player, t, price );
    }

    void payLine( Entity::Player& player, Ticket& t, uint32_t selector )
    {
      const int line = Ticket::nativeLine( selector );
      if( !line || Ticket::popcount( t.mask ) != 4 )
        return;
      Ticket before = t;
      uint32_t sum = 0;
      for( int i = 0; i < 3; ++i )
        sum += t.digit( Ticket::LINES[ line - 1 ][ i ] );
      uint32_t added = 0;
      if( award( player, t, line, added ) )
      {
        for( int i = 0; i < 9; ++i )
          if( !before.visible( i ) )
            sendOrder( player, 3, i % 3, i / 3, t.digit( i ) );
        sendOrder( player, 4, added, sum, 0 );
      }
    }

  }

  bool tryTalk( Entity::Player& player, uint64_t actorId, uint32_t eventId )
  {
    if( !Common::isOfflineSession() )
      return false;

    if( player.getTerritoryTypeId() != TerritoryId )
      return false;
    if( static_cast< uint32_t >( actorId ) != 5126537 )
      return false;
    if( eventId != BrokerId && eventId != 721122 )
      return false;

    auto& mgr = Common::Service< Manager::EventMgr >::ref();
    if( eventId == 721122 )
    {
      mgr.playScene( player, eventId, 0, 0 );
      return true;
    }
    if( atBroker( player ) )
      prompt( player );
    return true;
  }

  bool tryOrder( Entity::Player& player, uint32_t eventId, uint32_t order, uint32_t a, uint32_t b )
  {
    if( !Common::isOfflineSession() )
      return false;

    if( eventId != BrokerId )
      return false;

    if( !atBroker( player ) || player.getEvent( BrokerId )->getSceneYieldCallback() )
      return true;

    std::lock_guard< std::mutex > lock( ticketMutex );

    Ticket t;
    if( !load( player, t ) || !t.active() )
      return true;

    if( order == 8 )
    {
      const int pos = Ticket::position( a, b );
      if( pos != 0 && t.pick( pos ) )
      {
        if( save( player, t, player.getCurrency( Common::CurrencyType::Mgp ) ) )
        {
          sendOrder( player, 2, a, b, t.digit( pos - 1 ) );
        }
      }
    }
    else if( order == 9 )
    {
      payLine( player, t, a );
    }

    return true;
  }

  void restoreReveals( Entity::Player& player )
  {
    Ticket t;
    std::lock_guard< std::mutex > lock( ticketMutex );
    if( !load( player, t ) )
      return;

    bool first = true;
    for( int i = 0; i < 9; ++i )
    {
      if( !t.visible( i ) )
        continue;
      if( first )
      {
        first = false;
        continue;
      }
      sendOrder( player, 2, i % 3, i / 3, t.digit( i ) );
    }
  }

  bool handleCommand( Entity::Player& player, const std::string& command )
  {
    if( !Common::isOfflineSession() || command.compare( 0, 8, "!cactpot" ) != 0 )
      return false;
    std::istringstream ss( command );
    std::string token;
    ss >> token;
    if( token != "!cactpot" )
      return false;

    if( player.getTerritoryTypeId() != TerritoryId )
    {
      sendChat( player, "You must be in the Gold Saucer to use the Cactpot." );
      return true;
    }
    if( !player.isQuestCompleted( QuestId ) )
    {
      sendChat( player, "Complete Scratch It Rich before using the Cactpot." );
      return true;
    }
    if( !isIdle( player ) )
    {
      sendChat( player, "You must be idle to use the Cactpot." );
      return true;
    }

    std::lock_guard< std::mutex > lock( ticketMutex );
    Ticket ticket;
    if( !load( player, ticket ) )
    {
      sendChat( player, "Unable to load Mini Cactpot data." );
      return true;
    }

    std::string sub;
    if( !( ss >> sub ) )
    {
      sendGuide( player );
      sendChat( player,
                "Tickets bought today: " + std::to_string( ticket.day == currentDay() ? ticket.used : 0 ) + "/3." );
      if( ticket.active() )
        sendBoard( player, ticket );
      return true;
    }

    if( sub == "buy" )
    {
      std::string extra;
      if( ss >> extra )
      {
        sendGuide( player );
        return true;
      }

      if( buyTicket( player, ticket ) )
        sendBoard( player, ticket );
      return true;
    }

    if( sub == "pick" )
    {
      int pos;
      std::string extra;
      if( !parseStrictInt( ss, pos ) || ( ss >> extra ) || pos < 1 || pos > 9 )
      {
        sendGuide( player );
        return true;
      }
      if( !ticket.pick( pos ) )
      {
        sendChat( player, "You can't reveal that cell." );
        return true;
      }
      if( !save( player, ticket, player.getCurrency( Common::CurrencyType::Mgp ) ) )
      {
        sendChat( player, "Failed to save ticket." );
        return true;
      }
      sendBoard( player, ticket );
      return true;
    }

    if( sub == "line" )
    {
      int line;
      std::string extra;
      if( !parseStrictInt( ss, line ) || ( ss >> extra ) || line < 1 || line > 8 )
      {
        sendGuide( player );
        return true;
      }
      if( Ticket::popcount( ticket.mask ) != 4 )
      {
        sendChat( player, "Reveal 4 cells first (!cactpot pick <1-9>)." );
        return true;
      }

      std::string full;
      for( int i = 0; i < 9; ++i )
        full.push_back( static_cast< char >( '0' + ticket.digit( i ) ) );

      uint32_t added = 0;
      if( !award( player, ticket, line, added ) )
      {
        sendChat( player, "Failed to save ticket." );
        return true;
      }

      sendChat( player, "Board: " + full + " - line " + std::to_string( line ) + " pays " + std::to_string( added ) +
                            " MGP (" + std::to_string( player.getCurrency( Common::CurrencyType::Mgp ) ) + " total)." );
      return true;
    }

    sendGuide( player );
    return true;
  }
}
