#include "TestSuites.h"

#include <Action/Action.h>
#include <Actor/Player.h>
#include <Actor/BNpc.h>
#include <Exd/ExdData.h>
#include <Logging/Logger.h>
#include <Manager/EventMgr.h>
#include <Manager/TerritoryMgr.h>
#include <Quest/QuestRequirements.h>
#include <Script/NativeScriptMgr.h>
#include <Script/ScriptMgr.h>
#include <Service.h>
#include <StatusEffect/StatusEffect.h>
#include <WorldServer.h>
#include <Territory/InstanceObjectCache.h>
#include <Territory/Territory.h>

using namespace Sapphire;
using namespace Sapphire::World;

bool Tests::testRegionalQuests()
{
  auto& exd = Common::Service< Data::ExdData >::ref();
  auto& events = Common::Service< Manager::EventMgr >::ref();
  auto& scripts = Common::Service< Scripting::ScriptMgr >::ref().getNativeScriptHandler();
  auto& territories = Common::Service< Manager::TerritoryMgr >::ref();
  auto& cache = Common::Service< InstanceObjectCache >::ref();

  auto failed = []( uint32_t id, int line ) {
    Logger::error( "Regional quest {} failed at line {}", id, line );
    return false;
  };

  // These are the new routes, grouped by the last scene of their offer.
  // Reject each offer, then accept it using a preallocated journal slot.
  struct Offer
  {
    uint16_t accept;
    std::vector< uint32_t > ids;
  };
  const Offer offers[] = {
    { 1, {
      65968, 67094, 65662, 65681, 65698, 65691, 65749, 67096, 66369, 66370, 66371, 66373,
      66374, 66388, 66389, 66395, 66397, 66399, 66400, 66401, 66402, 66403, 66404, 66409
    } },
    { 2, { 65680, 65757, 65682, 65979, 65684, 65690, 65980, 65550, 65552 } },
    { 0, {
      65587, 65597, 65671, 65672, 65673, 65676, 65677, 65678, 65704, 65705, 65741, 65745,
      65790, 65810, 65828, 66071, 66113, 66146
    } },
    { 1, {
      65642, 65675, 66300, 66359, 66360, 66361, 66362, 66363, 66364, 66365, 66366, 66372,
      66377, 66378, 66380, 66385, 66387, 66394, 66396, 66406, 66410, 66411, 66415, 66416,
      66457, 66550, 66968
    } },
    { 0, {
      65652, 65656, 65758, 65759, 65760, 65761, 65762, 65763, 65765, 65767, 65791, 65793,
      65794, 65795, 65796, 65798, 65799, 65800, 65801, 65802, 65812, 65813, 65814, 65815,
      65816, 65830, 65831, 65832, 65833, 65834, 65840, 65844, 65848, 65849, 65852, 65854,
      65857, 65858, 65862, 65865, 65866, 65867, 65868, 65869, 65870, 65871, 65873, 65878,
      65885, 65886, 65887, 65888, 65889, 65933, 65934, 65935, 65936, 65937, 65938, 65939,
      65940, 65941, 65942, 65943, 65944, 65945, 65946, 65947, 65948, 65949, 65950, 65951,
      65952, 65953, 66002, 66003, 66004, 66006, 66007, 66008, 66009, 66010, 66011, 66012,
      66013, 66014, 66016, 66017, 66018, 66019, 66020, 66021, 66039, 66040, 66041, 66042,
      66066, 66067, 66068, 66081, 66090, 66091, 66094, 66098, 66102, 66103, 66109, 66114,
      66116, 66117, 66118, 66119, 66120, 66123, 66125, 66126, 66127, 66128, 66129, 66147,
      66149, 66150, 66151, 66152, 66153, 66160, 66161, 66162, 66163, 66164, 66165, 66166,
      66167, 66168, 66169, 66170, 66171, 66173, 66174, 66175, 66176, 66178, 66223, 66225, 66226,
      66229, 66233, 66315, 66585, 66643
    } },
    { 1, {
      65594, 65595, 65646, 65688, 65748, 65764, 65773, 65774, 65783, 65784, 65785, 65787,
      65788, 65811, 65823, 65825, 65826, 65829, 65845, 65846, 65847, 65850, 65851, 65853,
      65855, 65856, 65861, 65872, 65874, 65875, 65876, 65877, 65890, 65924, 65992, 65993,
      65994, 65995, 65996, 65997, 66005, 66022, 66023, 66064, 66069, 66080, 66088, 66089,
      66234, 66271, 66272, 66285, 66286, 66287, 66289, 66290, 66291, 66294, 66295, 66296,
      66316, 66317, 66349, 66591, 66597, 66609, 66627, 66633, 66639, 66644, 66645, 66646,
      66647, 66648, 66649, 66650, 66678, 66679, 66680, 66681, 66682, 66683, 66684, 66685,
      66686, 66687, 66688, 66703, 66704, 66705, 66706, 66707, 66708, 66709, 66710, 66746,
      65772, 65786, 65972, 66101, 66112, 66824, 66828, 66838, 67070,
      66749, 66750, 66825, 66826, 66827, 66830, 66831, 66833, 66834, 66835, 66836, 66837,
      66839, 66840, 66951, 66952, 66962, 66963, 66965, 66967, 66969, 66970, 66973, 66999, 67071,
      67072, 67073, 67074, 67075, 67076, 67077, 67078, 67079, 67082, 67660, 67661, 67662,
      67663, 67669, 67670, 67671, 67672, 67673, 67674, 67675, 67676, 67677, 67742, 67754,
      67755, 67756, 67757, 67758, 67759, 67760, 67865, 67866, 67867
    } },
    { 2, {
      66087, 66224, 66228, 66230, 66231, 66232, 66841, 66842, 66843
    } },
    { 90, {
      65766, 66015
    } },
    { 255, {
      65714, 65715, 65973, 66024, 66025, 66082, 66177, 66670
    } },
  };
  size_t tested = 0;
  for( const auto& offer : offers )
  {
    for( auto id : offer.ids )
    {
      auto row = exd.getRow< Excel::Quest >( id );
      auto script = scripts.getScript< ScriptAPI::QuestScript >( id );
      if( !row || !script || !row->data().ClassLevel || row->data().ClassLevel > 49 )
        return failed( id, __LINE__ );

      const auto giver = row->data().Client;
      auto pPlayer = Entity::make_Player();
      pPlayer->setId( 0x1000000a );
      if( QuestRequirements::isJobUnlock( row->data() ) )
      {
        // The script checks the equipped class on each conversation.
        auto train = [ & ]( uint32_t category, uint8_t level ) {
          auto group = exd.getRow< Excel::ClassJobCategory >( category );
          if( !group )
            return false;
          const auto& classes = group->data().ClassJob;
          for( size_t i = 1; i < std::size( classes ); ++i )
          {
            if( !classes[ i ] )
              continue;
            pPlayer->setClassJob( static_cast< Common::ClassJob >( i ) );
            pPlayer->setLevel( level );
            return true;
          }
          return false;
        };
        if( !train( row->data().ClassJob2, row->data().ClassLevel2 ) ||
            !train( row->data().ClassJob, row->data().ClassLevel ) )
          return failed( id, __LINE__ );
      }
      auto& quest = pPlayer->getQuestByIndex( 0 );
      quest = Quest( static_cast< uint16_t >( id ), 0, 0 );
      if( id == 65968 )
      {
        if( script->getQuestAvailability( *pPlayer, id ) != Event::EventHandler::QuestAvailability::Invisible )
          return failed( id, __LINE__ );
        for( auto mount : { 28, 29, 30, 31, 40, 43 } )
          pPlayer->unlockMount( mount );
        if( script->getQuestAvailability( *pPlayer, id ) != Event::EventHandler::QuestAvailability::Available )
          return failed( id, __LINE__ );
      }
      auto talk = [ & ] {
        events.eventStart( *pPlayer, giver, id, Event::EventHandler::Talk, 0, 0 );
        script->onTalk( quest, *pPlayer, giver );
        return pPlayer->getEvent( id ) && pPlayer->getEvent( id )->acceptsReturn( 0 );
      };
      if( !talk() )
        return failed( id, __LINE__ );
      events.handleReturnEventScene( *pPlayer, id, 0, 0, 1, { 0 } );
      if( quest.getSeq() || pPlayer->isQuestCompleted( id ) )
        return failed( id, __LINE__ );

      // Immediate guild registrations have no journal entry. Transfers are
      // checked separately so the test never moves a disconnected player.
      if( offer.accept != 255 )
      {
        if( !talk() )
          return failed( id, __LINE__ );
        for( uint16_t scene = 0; scene <= offer.accept; ++scene )
        {
          if( offer.accept > 2 && scene == 1 )
            scene = offer.accept;
          if( !pPlayer->getEvent( id ) || !pPlayer->getEvent( id )->acceptsReturn( scene ) )
            return failed( id, __LINE__ );
          events.handleReturnEventScene( *pPlayer, id, scene, 0, 1, { 1 } );
        }
        auto first = 255u;
        for( const auto& todo : row->data().QuestTodo )
        {
          if( todo.TodoSequence && todo.TodoSequence < first )
            first = todo.TodoSequence;
        }
        if( quest.getSeq() != first )
          return failed( id, __LINE__ );
      }
      recordCoverage( id, Coverage::Interaction );
      ++tested;
    }
  }

  for( const auto& [ range, zone ] : std::initializer_list< std::pair< uint32_t, uint16_t > >{
         { 5049372, 137 }, { 4087066, 210 }, { 4107979, 131 }, { 4146949, 198 }, { 4169071, 129 },
         { 4103402, 128 }, { 4102790, 128 }, { 4103399, 128 }, { 4102803, 132 },
         { 4103382, 132 }, { 4103392, 132 }, { 4102780, 130 }, { 4103339, 130 }, { 4103351, 130 } } )
  {
    auto info = cache.getPopRangeInfo( range );
    if( !info || info->m_territoryTypeId != zone )
      return failed( range, __LINE__ );
  }

  auto pPlayer = Entity::make_Player();
  pPlayer->setId( 0x1000000a );
  auto& quest = pPlayer->getQuestByIndex( 0 );
  auto speak = [ & ]( uint32_t id, uint32_t actor, uint16_t scene, uint32_t answer ) {
    events.eventStart( *pPlayer, actor, id, Event::EventHandler::Talk, 0, 0 );
    scripts.getScript< ScriptAPI::QuestScript >( id )->onTalk( quest, *pPlayer, actor );
    if( !pPlayer->getEvent( id ) || !pPlayer->getEvent( id )->acceptsReturn( scene ) )
      return false;
    events.handleReturnEventScene( *pPlayer, id, scene, 0, 1, { answer } );
    return true;
  };

  // Bird's-eye View opens the item prompt on talk. Only using the item at
  // a new site spends a charge, and the fourth site unlocks the report.
  auto survey = scripts.getScript< ScriptAPI::QuestScript >( 66388 );
  quest = Quest( static_cast< uint16_t >( 66388 ), 2, 0 );
  quest.setUI8CL( 4 );
  if( !speak( 66388, 2002064, 10, 0 ) || quest.getUI8CL() != 4 )
    return failed( 66388, __LINE__ );
  survey->onEventItem( quest, *pPlayer, 2002064 );
  survey->onEventItem( quest, *pPlayer, 2002064 );
  if( quest.getUI8AH() != 1 || quest.getUI8CL() != 3 )
    return failed( 66388, __LINE__ );
  survey->onEventItem( quest, *pPlayer, 2002677 );
  survey->onEventItem( quest, *pPlayer, 2002066 );
  if( quest.getSeq() != 2 || quest.getUI8CL() != 1 )
    return failed( 66388, __LINE__ );
  survey->onEventItem( quest, *pPlayer, 2002065 );
  if( quest.getSeq() != 3 || quest.getUI8CL() )
    return failed( 66388, __LINE__ );

  // A Sight to Behold requires /lookout at the vista in Old Gridania.
  auto vista = scripts.getScript< ScriptAPI::QuestScript >( 65698 );
  quest = Quest( static_cast< uint16_t >( 65698 ), 3, 0 );
  pPlayer->setTerritoryTypeId( 133 );
  events.eventStart( *pPlayer, pPlayer->getId(), 65698, Event::EventHandler::Emote, 0, 22 );
  vista->onEmote( quest, 0, 22, *pPlayer );
  pPlayer->setPos( { -150.987f, 4.f, -28.9235f }, false );
  vista->onEmote( quest, 0, 11, *pPlayer );
  if( pPlayer->getEvent( 65698 )->acceptsReturn( 7 ) )
    return failed( 65698, __LINE__ );
  vista->onEmote( quest, 0, 22, *pPlayer );
  if( !pPlayer->getEvent( 65698 )->acceptsReturn( 7 ) )
    return failed( 65698, __LINE__ );
  events.handleReturnEventScene( *pPlayer, 65698, 7, 0, 0, {} );
  if( quest.getSeq() != 255 )
    return failed( 65698, __LINE__ );

  // The checkpoint warns a visible Rogue. While hidden all three listening
  // spots are required, in any order.
  auto stealth = scripts.getScript< ScriptAPI::QuestScript >( 65662 );
  quest = Quest( static_cast< uint16_t >( 65662 ), 4, 0 );
  auto listen = [ & ]( uint32_t range, uint16_t scene ) {
    events.eventStart( *pPlayer, pPlayer->getId(), 65662, Event::EventHandler::WithinRange, 1, range );
    stealth->onWithinRange( quest, *pPlayer, 65662, range, 0, 0, 0 );
    auto event = pPlayer->getEvent( 65662 );
    if( !event || !event->acceptsReturn( scene ) )
      return false;
    events.handleReturnEventScene( *pPlayer, 65662, scene, 0, 0, {} );
    return true;
  };
  if( !listen( 5102250, 9 ) || quest.getBitFlag8( 1 ) )
    return failed( 65662, __LINE__ );
  // Applying a status recalculates stats from equipped items and class level.
  pPlayer->initInventory();
  pPlayer->setClassJob( Common::ClassJob::Rogue );
  pPlayer->setLevel( 10 );
  pPlayer->addStatusEffect( StatusEffect::make_StatusEffect( 1108, pPlayer, pPlayer, 18000, 3000 ) );
  if( !listen( 5098053, 7 ) || !listen( 5102250, 6 ) || quest.getSeq() != 4 ||
      !listen( 5098095, 8 ) || quest.getSeq() != 5 )
    return failed( 65662, __LINE__ );

  pPlayer->removeSingleStatusEffectById( 1108 );

  // Survey Says permits any order, with just one answer per resident.
  quest = Quest( static_cast< uint16_t >( 66360 ), 1, 0 );
  if( !speak( 66360, 1006292, 4, 1 ) || !quest.getBitFlag8( 3 ) || quest.getUI8AH() != 1 )
    return failed( 66360, __LINE__ );
  scripts.getScript< ScriptAPI::QuestScript >( 66360 )->onTalk( quest, *pPlayer, 1006292 );
  if( pPlayer->getEvent( 66360 ) || !speak( 66360, 1006290, 2, 1 ) || quest.getUI8AH() != 2 ||
      !speak( 66360, 1006291, 3, 1 ) || quest.getSeq() != 255 || quest.getUI8AH() )
    return failed( 66360, __LINE__ );

  // Scent of Cinnamon transfers both sacks together and replaces them with cookies.
  for( bool esmourFirst : { false, true } )
  {
    quest = Quest( static_cast< uint16_t >( 66411 ), 1, 0 );
    if( !speak( 66411, esmourFirst ? 1003946 : 1004575, esmourFirst ? 2 : 3, 1 ) ||
        quest.getUI8BL() != esmourFirst || quest.getUI8CH() == esmourFirst ||
        !speak( 66411, esmourFirst ? 1004575 : 1003946, esmourFirst ? 3 : 2, 1 ) ||
        quest.getSeq() != 2 || !speak( 66411, 1004506, 4, 0 ) ||
        quest.getUI8BH() != 1 || quest.getUI8BL() != 1 || quest.getUI8CH() )
      return failed( 66411, __LINE__ );
  }
  if( !speak( 66411, 1004506, 4, 1 ) )
    return failed( 66411, __LINE__ );
  events.handleReturnEventScene( *pPlayer, 66411, 5, 0, 0, {} );
  if( quest.getSeq() != 3 || !quest.getUI8BH() || quest.getUI8BL() || quest.getUI8CH() ||
      !speak( 66411, 1006355, 6, 1 ) )
    return failed( 66411, __LINE__ );
  events.handleReturnEventScene( *pPlayer, 66411, 7, 0, 0, {} );
  if( quest.getSeq() != 255 || quest.getUI8BH() )
    return failed( 66411, __LINE__ );

  // Two distinct guards must die before the rescue interaction. The range
  // stays active until both are credited, including after a retry.
  auto springs = territories.getTerritoryByTypeId( 146 );
  if( !springs )
    return failed( 66359, __LINE__ );
  auto rescue = scripts.getScript< ScriptAPI::QuestScript >( 66359 );
  quest = Quest( static_cast< uint16_t >( 66359 ), 1, 0 );
  for( uint32_t layout : { 4293202, 4293203 } )
  {
    auto guard = springs->createBNpcFromLayoutIdNoPush( layout, 0, Common::BNpcType::Enemy, pPlayer->getId() );
    if( !guard )
      return failed( 66359, __LINE__ );
    rescue->onBNpcKill( quest, *guard, *pPlayer );
    rescue->onBNpcKill( quest, *guard, *pPlayer );
    if( quest.getSeq() != 1 || quest.getUI8AL() != layout - 4293201 )
      return failed( 66359, __LINE__ );
  }

  // Collect five corks from the actual Wineport spawn and keep them on cancellation.
  auto wineport = territories.getTerritoryByTypeId( 137 );
  if( !wineport )
    return failed( 66378, __LINE__ );
  auto cork = wineport->createBNpcFromLayoutIdNoPush( 3967248, 0, Common::BNpcType::Enemy );
  if( !cork )
    return failed( 66378, __LINE__ );
  auto gather = scripts.getScript< ScriptAPI::QuestScript >( 66378 );
  quest = Quest( static_cast< uint16_t >( 66378 ), 1, 0 );
  for( uint8_t count = 1; count <= 5; ++count )
  {
    gather->onBNpcKill( quest, *cork, *pPlayer );
    if( quest.getUI8BH() != count || quest.getSeq() != ( count == 5 ? 255 : 1 ) )
      return failed( 66378, __LINE__ );
  }
  if( !speak( 66378, 1006306, 2, 0 ) || quest.getUI8BH() != 5 || quest.getSeq() != 255 )
    return failed( 66378, __LINE__ );

  // Riddle choices survive repeated clues and only the matching location
  // and emote for the original Grand Company may advance the journal.
  pPlayer->updateQuestsCompleted( static_cast< uint16_t >( 66216 ) );
  quest = Quest( static_cast< uint16_t >( 66973 ), 1, 0 );
  if( !speak( 66973, 1008962, 2, 0 ) || quest.getSeq() != 2 || !quest.getUI8BH() ||
      !speak( 66973, 1008961, 8, 0 ) || quest.getSeq() != 3 || !quest.getUI8CL() || quest.getUI8CL() > 3 )
    return failed( 66973, __LINE__ );
  const auto clue = quest.getUI8CL();
  if( !speak( 66973, 2004132, 34, 0 ) || quest.getUI8CL() != clue || quest.getSeq() != 3 )
    return failed( 66973, __LINE__ );
  auto riddle = scripts.getScript< ScriptAPI::QuestScript >( 66973 );
  riddle->onTalk( quest, *pPlayer, 2004109 );
  if( pPlayer->getEvent( 66973 ) )
    return failed( 66973, __LINE__ );
  quest.setUI8CL( 2 );
  if( !speak( 66973, 2004110, 19, 0 ) || !pPlayer->getEvent( 66973 ) || !pPlayer->getEvent( 66973 )->acceptsReturn( 20 ) )
    return failed( 66973, __LINE__ );
  events.handleReturnEventScene( *pPlayer, 66973, 20, 0, 0, {} );
  if( quest.getSeq() != 4 || !speak( 66973, 1008961, 36, 0 ) || quest.getSeq() != 5 )
    return failed( 66973, __LINE__ );
  quest.setUI8CL( 1 );
  riddle->onEmote( quest, 2004120, 11, *pPlayer );
  if( pPlayer->getEvent( 66973 ) )
    return failed( 66973, __LINE__ );
  events.eventStart( *pPlayer, 2004120, 66973, Event::EventHandler::Nest, 0, 0 );
  riddle->onEmote( quest, 2004120, 34, *pPlayer );
  events.handleReturnEventScene( *pPlayer, 66973, 39, 0, 0, {} );
  if( quest.getSeq() != 6 )
    return failed( 66973, __LINE__ );

  // Only a credited follow-up FATE supplies the brickman. Replaying a
  // result must not duplicate the event item or close the quest.
  const auto& playerEvents = Common::Service< WorldServer >::ref().playerEvents();
  for( uint32_t fate : { 661, 667, 669, 671, 673, 675, 677 } )
  {
    quest = Quest( static_cast< uint16_t >( 66824 ), 2, 0 );
    playerEvents.fateCredited.publish( { *pPlayer, 660 } );
    if( quest.getSeq() != 2 || quest.getUI8BH() )
      return failed( 66824, __LINE__ );
    playerEvents.fateCredited.publish( { *pPlayer, fate } );
    playerEvents.fateCredited.publish( { *pPlayer, fate } );
    if( quest.getSeq() != 255 || quest.getUI8BH() != 1 )
      return failed( 66824, __LINE__ );
  }

  // Reyner must receive the letter before the duty can be offered.
  quest = Quest( static_cast< uint16_t >( 66080 ), 1, 0 );
  quest.setUI8BH( 1 );
  if( !speak( 66080, 1003282, 2, 0 ) || quest.getSeq() != 1 || !quest.getUI8BH() ||
      !speak( 66080, 1003282, 2, 1 ) || !pPlayer->getEvent( 66080 ) || !pPlayer->getEvent( 66080 )->acceptsReturn( 3 ) )
    return failed( 66080, __LINE__ );
  events.handleReturnEventScene( *pPlayer, 66080, 3, 0, 0, {} );
  if( quest.getSeq() != 2 || quest.getUI8BH() || !speak( 66080, 1003283, 4, 0 ) || quest.getSeq() != 2 )
    return failed( 66080, __LINE__ );

  // One emote per worker. Repeating an emote must not fill another worker's slot.
  const uint32_t emoteId = 65762;
  auto script = scripts.getScript< ScriptAPI::QuestScript >( emoteId );
  quest = Quest( static_cast< uint16_t >( emoteId ), 1, 0 );
  script->onEmote( quest, 1003681, 11, *pPlayer );
  if( pPlayer->getEvent( emoteId ) || quest.getUI8AL() )
    return failed( emoteId, __LINE__ );
  for( uint8_t i = 1; i <= 4; ++i )
  {
    events.eventStart( *pPlayer, 1003680 + i, emoteId, Event::EventHandler::Nest, 0, 0 );
    script->onEmote( quest, 1003680 + i, 12, *pPlayer );
    events.handleReturnEventScene( *pPlayer, emoteId, i, 0, 0, {} );
    script->onEmote( quest, 1003680 + i, 12, *pPlayer );
    if( i < 4 && ( !quest.getBitFlag8( i ) || quest.getUI8AL() != i || pPlayer->getEvent( emoteId ) ) )
      return failed( emoteId, __LINE__ );
  }
  if( quest.getSeq() != 255 || quest.getUI8AL() || quest.getBitFlag8( 1 ) )
    return failed( emoteId, __LINE__ );

  // A Sheepish Request counts four kills. Another player's private spawn is ineligible.
  auto zone = territories.getTerritoryByTypeId( 134 );
  if( !zone )
    return failed( 65652, __LINE__ );
  auto enemy = zone->createBNpcFromLayoutIdNoPush( 3929379, 0, Common::BNpcType::Enemy );
  if( !enemy || enemy->getBNpcBaseId() != 338 )
    return failed( 65652, __LINE__ );
  quest = Quest( static_cast< uint16_t >( 65652 ), 1, 0 );
  if( !speak( 65652, 1003603, 2, 0 ) || quest.getSeq() != 2 )
    return failed( 65652, __LINE__ );
  auto hunt = scripts.getScript< ScriptAPI::QuestScript >( 65652 );
  enemy->setTriggerOwnerId( pPlayer->getId() + 1 );
  hunt->onBNpcKill( quest, *enemy, *pPlayer );
  if( quest.getUI8AL() )
    return failed( 65652, __LINE__ );
  enemy->setTriggerOwnerId( 0 );
  for( uint8_t i = 0; i < 4; ++i )
    hunt->onBNpcKill( quest, *enemy, *pPlayer );
  if( quest.getSeq() != 255 || quest.getUI8BH() != 4 || !speak( 65652, 1000959, 3, 0 ) || quest.getSeq() != 255 )
    return failed( 65652, __LINE__ );

  // Burning Up the Quarter Malm requires three Snap Punch hits on Qiqirn.
  zone = territories.getTerritoryByTypeId( 148 );
  if( !zone )
    return failed( 66091, __LINE__ );
  auto pQiqirn = zone->createBNpcFromLayoutIdNoPush( 1411238, 0, Common::BNpcType::Enemy );
  if( !pQiqirn || pQiqirn->getBNpcBaseId() != 771 )
    return failed( 66091, __LINE__ );

  auto& scriptMgr = Common::Service< Scripting::ScriptMgr >::ref();
  auto hit = [&]( uint32_t actionId, const Entity::BNpcPtr& pTarget ) {
    Action::Action action( pPlayer, actionId, 0 );
    action.getHitCharas().push_back( pTarget );
    scriptMgr.onAfterBuildEffect( action );
  };
  for( uint32_t id : { 66091, 66234 } )
  {
    quest = Quest( static_cast< uint16_t >( id ), 3, 0 );
    hit( 53, pQiqirn );
    hit( 56, enemy );
    pQiqirn->setTriggerOwnerId( pPlayer->getId() + 1 );
    hit( 56, pQiqirn );
    pQiqirn->setTriggerOwnerId( 0 );
    if( quest.getSeq() != 3 || quest.getUI8BH() )
      return failed( id, __LINE__ );
    hit( 56, pQiqirn );
    hit( 56, pQiqirn );
    if( quest.getSeq() != 3 || quest.getUI8BH() != 2 )
      return failed( id, __LINE__ );
    hit( 56, pQiqirn );
    if( quest.getSeq() != 255 )
      return failed( id, __LINE__ );
  }

  auto ambushItem = [ & ]( uint32_t id, uint16_t territory, uint8_t sequence, uint32_t object,
                           uint16_t scene, uint32_t layout ) {
    auto area = territories.getTerritoryByTypeId( territory );
    if( !area )
      area = territories.createTerritoryInstance( territory );
    if( !area )
      return false;
    auto route = scripts.getScript< ScriptAPI::QuestScript >( id );
    pPlayer->setTerritoryTypeId( territory );
    pPlayer->setTerritoryId( area->getGuId() );
    pPlayer->setHp( 100 );
    quest = Quest( static_cast< uint16_t >( id ), sequence, 0 );
    quest.setUI8BH( 1 );
    events.eventStart( *pPlayer, object, id, Event::EventHandler::Talk, 0, 0 );
    route->onTalk( quest, *pPlayer, object );
    auto action = pPlayer->getCurrentAction();
    if( !action )
      return false;
    action->execute();
    pPlayer->setCurrentAction( nullptr );
    events.handleReturnEventScene( *pPlayer, id, scene, 0, 0, {} );
    auto mob = area->getActiveBNpcByLayoutIdAndTriggerOwner( layout, pPlayer->getId() );
    if( !mob || mob->getInvincibilityType() != Common::InvincibilityIgnoreDamage )
      return false;
    auto apply = [ & ] {
      events.eventStart( *pPlayer, mob->getId(), id, Event::EventHandler::ActionResult, 0, 0 );
      route->onEventItem( quest, *pPlayer, mob->getBNpcBaseId() );
      events.checkEvent( *pPlayer, id );
    };
    mob->setTriggerOwnerId( pPlayer->getId() + 1 );
    apply();
    if( mob->getInvincibilityType() != Common::InvincibilityIgnoreDamage )
      return false;
    mob->setTriggerOwnerId( pPlayer->getId() );
    apply();
    if( mob->getInvincibilityType() != Common::InvincibilityNone || quest.getSeq() != sequence )
      return false;
    route->onBNpcKill( quest, *mob, *pPlayer );
    mob->hateListClear();
    area->removeActor( mob );
    return quest.getSeq() == 255;
  };
  if( !ambushItem( 66370, 137, 2, 2002052, 3, 4293258 ) )
    return failed( 66370, __LINE__ );
  if( !ambushItem( 66397, 180, 3, 2002089, 5, 4294228 ) )
    return failed( 66397, __LINE__ );

  Logger::info( "{} regional quest offers, travel ranges, emotes, stealth, ambush items, action hits, hunt credit and delivery cancellation passed", tested );
  return true;
}
