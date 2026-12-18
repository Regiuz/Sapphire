#include "quest/subquest/FieldQuest.h"
#include <Inventory/Item.h>
#include <Random/RNGMgr.h>

using namespace Sapphire;

// The Greatest Story Never Told
class SubFst999 : public ScriptAPI::FieldQuest
{
  static constexpr uint32_t ValiantHart = 1008961;
  static constexpr uint32_t SilentKing = 2004132;
  static constexpr uint32_t Markings = 2004136;

  // Each company has a different answer in each of the three clue sets.
  // The client uses CL to select the set when displaying the clue and when
  // deciding which objects accept an interaction.
  struct Riddle
  {
    uint32_t companyQuest;
    uint32_t explorer;
    uint32_t locations[ 3 ];
    uint8_t emotes[ 3 ];
    uint32_t jewellery[ 3 ];
  };

  static constexpr Riddle Riddles[] = {
    { 66216, 1008962, { 2004113, 2004110, 2004108 }, { 34, 21, 49 }, { 4214, 4109, 4442 } },
    { 66217, 1008963, { 2004109, 2004111, 2004114 }, { 11, 3, 33 }, { 4218, 4113, 4446 } },
    { 66218, 1008964, { 2004107, 2004112, 2004115 }, { 18, 17, 26 }, { 4222, 4117, 4450 } }
  };

public:
  SubFst999() : FieldQuest( 66973, ValiantHart, Markings, 71 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    const auto seq = quest.getSeq();
    if( seq == Seq0 )
      return FieldQuest::onTalk( quest, player, actorId );

    const auto company = companyIndex( player );
    if( company == std::size( Riddles ) )
      return;

    const auto& riddle = Riddles[ company ];
    if( actorId == ValiantHart )
    {
      switch( seq )
      {
        case 1: return hint( player, 6 );
        case 2: return solve( player, seq, 8 );
        case 3: return hint( player, 35 );
        case 4: return solve( player, seq, 36 );
        case 5: return hint( player, 58 );
        case 6: return solve( player, seq, 59 );
        case 7: return hint( player, 67 );
        case 8: return solve( player, seq, 68 );
        case SeqFinish: return hint( player, 73 );
      }
    }

    if( actorId == SilentKing && seq != 7 )
    {
      static constexpr uint16_t clues[] = { 0, 7, 9, 34, 37, 57, 60, 0, 69 };
      if( seq == SeqFinish )
        hint( player, 72 );
      else if( seq < std::size( clues ) )
        hint( player, clues[ seq ] );
      return;
    }

    const auto set = quest.getUI8CL();
    switch( seq )
    {
      case 1:
        if( actorId == 1001294 )
          return hint( player, 5 );
        if( actorId == riddle.explorer )
          return solve( player, seq, 2 + company );
        break;
      case 2:
        if( actorId == riddle.explorer )
          return hint( player, 10 + company );
        break;
      case 3:
        if( actorId == 1002768 || actorId == 1003556 || actorId == 1001474 )
          return hint( player, actorId == 1002768 ? 31 : actorId == 1003556 ? 32 : 33 );
        if( set && set <= 3 && actorId == riddle.locations[ set - 1 ] )
        {
          const uint16_t scene = 13 + 2 * ( 3 * ( set - 1 ) + company );
          eventMgr().playQuestScene( player, getId(), scene, HIDE_HOTBAR,
            [ this, scene ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
            {
              if( quest.getSeq() == 3 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
                solve( player, 3, scene + 1 );
            } );
        }
        break;
      case 5:
        if( actorId == 2004153 )
          return hint( player, 56 );
        if( actorId >= 2004120 && actorId <= 2004128 )
          return hint( player, 38 + 2 * ( actorId - 2004120 ) );
        break;
      case 7:
        if( actorId == 1003908 || actorId == 1000768 || actorId == 1001217 )
          return hint( player, actorId == 1003908 ? 64 : actorId == 1000768 ? 65 : 66 );
        if( set && set <= 3 && actorId == SilentKing + set - 1 )
        {
          if( equipped( player, riddle.jewellery[ set - 1 ] ) )
            return solve( player, seq, 60 + set );
          return hint( player, 60 + set );
        }
        break;
      case SeqFinish:
        if( actorId == Markings )
        {
          eventMgr().playQuestScene( player, getId(), 70, HIDE_HOTBAR,
            [ this ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
            {
              if( quest.getSeq() == SeqFinish && result.errorCode == Common::EVENT_SCENE_SUCCESS && equipped( player, 4305 ) )
                FieldQuest::onTalk( quest, player, Markings );
            } );
        }
        break;
    }
  }

  void onEmote( World::Quest& quest, uint64_t actorId, uint32_t emoteId, Entity::Player& player ) override
  {
    const auto set = quest.getUI8CL();
    const auto company = companyIndex( player );
    if( quest.getSeq() != 5 || !set || set > 3 || company == std::size( Riddles ) )
      return;

    const auto index = 3 * ( set - 1 ) + company;
    if( actorId == 2004120 + index && emoteId == Riddles[ company ].emotes[ set - 1 ] )
      solve( player, 5, 39 + 2 * index );
  }

private:
  static size_t companyIndex( Entity::Player& player )
  {
    for( size_t i = 0; i < std::size( Riddles ); ++i )
    {
      if( player.isQuestCompleted( Riddles[ i ].companyQuest ) )
        return i;
    }
    return std::size( Riddles );
  }

  static bool equipped( Entity::Player& player, uint32_t id )
  {
    for( uint16_t slot = Common::GearSetSlot::Ear; slot <= Common::GearSetSlot::Ring2; ++slot )
    {
      auto pItem = player.getItemAt( Common::GearSet0, slot );
      if( pItem && pItem->getId() == id )
        return true;
    }
    return false;
  }

  void hint( Entity::Player& player, uint16_t scene )
  {
    eventMgr().playQuestScene( player, getId(), scene, HIDE_HOTBAR );
  }

  void solve( Entity::Player& player, uint8_t sequence, uint16_t scene )
  {
    eventMgr().playQuestScene( player, getId(), scene, HIDE_HOTBAR,
      [ sequence ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
      {
        if( result.errorCode != Common::EVENT_SCENE_SUCCESS || quest.getSeq() != sequence )
          return;

        if( sequence == 2 || sequence == 4 || sequence == 6 )
        {
          auto& rng = Common::Service< Common::Random::RNGMgr >::ref();
          quest.setUI8CL( rng.getRandGenerator< int >( 1, 3 ).next() );
        }
        quest.setUI8BH( sequence == 1 || sequence == 3 || sequence == 5 || sequence >= 7 ? 1 : 0 );
        quest.setSeq( sequence == 8 ? SeqFinish : sequence + 1 );
      } );
  }
};

EXPOSE_SCRIPT( SubFst999 );
