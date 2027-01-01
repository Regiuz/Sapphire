#include "HardTrial.h"
#include "Manager/ActionMgr.h"
#include "Actor/EventObject.h"
#include "Actor/Player.h"
#include "Action/Action.h"
#include "StatusEffect/StatusEffect.h"
#include "Territory/HowlingEye.h"
#include "Network/CommonActorControl.h"
#include "Network/Util/PacketUtil.h"
#include <Random/RNGMgr.h>
#include <array>
#include <cmath>

namespace Sapphire::World::Encounter
{
  struct HardTrial::Wind
  {
    struct Pillar
    {
      Entity::EventObjectPtr stone, collision;
      Enemy rock;
    };
    std::array< Pillar, HowlingEye::Pillars > pillars;
    struct Feather
    {
      uint64_t born{}, move{}, expire{};
      uint32_t destination{};
    };
    std::map< uint32_t, Feather > feathers;
    uint32_t jumpFlags{}, stageFlags{};
    bool returning{};
    Action::ActionPtr song;
    Point source{};
    uint64_t blast{}, shriekAt{}, healAt{}, nextSong{};
    enum class Pair { Absent, Arriving, Fighting, Departing, Landing, Casting };
    Pair pair{};
    uint64_t pairAt{};
    std::array< bool, 2 > shriekStarted{};
    uint64_t stageAt{};
    unsigned plumeWave{};
    enum class Approach { Waiting, Flying, Landing, Ready };
    Approach approach{};
    unsigned sisters{}, pulse{}, rotation{};
    uint32_t green{}, red{};
    unsigned talkCycle{}, eyeCycle{};
  };

  uint16_t HardTrial::aerialBlastPotency( uint16_t base ) const
  {
    unsigned lost = 0;
    if( wind )
      for( const auto& pillar : wind->pillars )
      {
        const auto hp = pillar.rock && pillar.rock->isAlive() ? pillar.rock->getHp() : 0u;
        lost += HowlingEye::Sections - HowlingEye::sectionsRemaining( hp, HowlingEye::HardMonolithHp );
      }
    // Snapshot when the cast starts, before the impact destroys the rocks.
    return static_cast< uint16_t >( base + base * lost / 12 );
  }

  void HardTrial::clearGaruda()
  {
    for( auto& rock : wind->pillars )
    {
      if( rock.stone ) rock.stone->setHidden( false );
      if( rock.collision ) rock.collision->setHidden( false );
    }
    if( boss && wind->jumpFlags ) boss->removeFlag( wind->jumpFlags );
    if( boss && wind->stageFlags ) boss->removeFlag( wind->stageFlags );
    wind.reset();
  }

  bool HardTrial::garudaHealer( uint32_t layout ) const
  {
    return wind && wind->green == layout;
  }

  bool HardTrial::garudaPriority( uint32_t layout ) const
  {
    if( !wind || !wind->blast ) return true;
    const auto active = [&]( uint32_t id ) {
      auto add = fight.getBNpc( id );
      return add && add->isAlive();
    };
    if( active( 4261629 ) ) return layout == 4261629;
    if( wind->green && active( wind->green ) ) return layout == wind->green;
    return layout == wind->red;
  }

  void HardTrial::garuda()
  {
    if( !wind )
    {
      wind = std::make_shared< Wind >();
      const std::string name = "sgbg_r1fa_a_rockcol";
      auto instance = fight.m_pTeri->getAsInstanceContent();
      unsigned i = 0;
      for( auto& rock : wind->pillars )
      {
        rock.stone = instance->getEObjByName( i ? name + "_" + std::to_string( i ) : name );
        rock.collision = instance->getEObjByName( name + "_" + std::to_string( i + 4 ) );
        rock.rock = fight.getBNpc( HowlingEye::FirstHardMonolith + i );
        ++i;
      }
      wind->nextSong = start + 19000;
    }
    auto& w = *wind;
    const auto center = fight.getArenaCenter();
    auto& actions = Common::Service< Manager::ActionMgr >::ref();
    const auto alive = []( const Enemy& a ) { return a && a->isAlive(); };
    for( auto& pillar : w.pillars )
    {
      const bool gone = !alive( pillar.rock );
      for( const auto& part : { pillar.stone, pillar.collision } )
        if( part && ( part->getPermissionInvisibility() != 0 ) != gone )
          part->setHidden( gone );
    }

    // Snapshot the origin before creating the action. Its native area filter
    // and the party's shelter points use the same living monoliths.
    if( w.song && w.song != boss->getCurrentAction() )
    {
      if( !w.song->isInterrupted() && !w.song->getCastTimeRest() )
        record( w.song->getId() );
      else
        w.nextSong = now + 2000;
      w.song.reset();
    }
    if( !w.jumpFlags && !w.returning && !finished( 1385 ) && !motion.action &&
        !transition && !boss->getCurrentAction() && now + 2600 >= w.nextSong &&
        boss->getHpPercent() > 50 )
    {
      w.jumpFlags = ( Entity::Immobile | Entity::TurningDisabled | Entity::AutoAttackDisabled |
                      Entity::Untargetable ) & ~boss->getFlags();
      boss->setFlag( w.jumpFlags );
      playTimeline( 1415 );
      w.nextSong = now + 2600;
    }
    if( w.jumpFlags && !w.returning && now + 1100 >= w.nextSong )
    {
      // Slow pulls alternate a north Song with a center Shriek. Both
      // resolve cover from the landing point, before pillar damage.
      const bool shriek = count( 1390 ) > count( 1384 );
      w.source = shriek ? center : center + Point{ 0.f, 0.f, -21.7f };
      boss->setRot( 0.f );
      boss->warpTo( w.source );
      playTimeline( 1416 );
      w.returning = true;
    }
    if( w.returning && now >= w.nextSong )
    {
      boss->removeFlag( w.jumpFlags );
      w.jumpFlags = 0;
      w.returning = false;
      w.nextSong = now + 3000;
      const bool shriek = count( 1390 ) > count( 1384 );
      if( actions.handleTargetedAction( *boss, shriek ? 1384 : 1390, boss->getId(), 0, 1890 ) )
      {
        w.song = boss->getCurrentAction();
        w.nextSong = now + 78000;
        notice( shriek ? "Mistral Shriek! Take cover behind a pillar." :
                          "Mistral Song! Take cover behind a pillar." );
      }
    }
    if( w.song )
      for( const auto& player : party )
      {
        if( !w.song->coversPosition( player->getPos() ) ) continue;
        float best = 100.f;
        Point shelter{};
        for( const auto& pillar : w.pillars )
        {
          if( !alive( pillar.rock ) ) continue;
          auto r = pillar.rock->getPos();
          auto dest = r + ( r - w.source ) * ( 3.f / std::max( 1.f, distance( r, w.source ) ) );
          dest.y = center.y;
          const auto dist = distance( dest, player->getPos() );
          if( dist < best )
          {
            best = dist;
            shelter = dest;
          }
        }
        if( best < 100.f ) seek( shelter, 1.5f, player->getId() );
      }

    // A surviving feather detonates once. A fresh spawn gets its own timer,
    // including layouts reused during the rotating tornadoes.
    for( const auto& actor : fight.m_definition.participants )
    {
      auto plume = fight.getBNpc( actor.layoutId );
      if( !plume ) continue;
      if( !plume->isAlive() )
      {
        w.feathers.erase( plume->getId() );
        continue;
      }
      const auto name = plume->getBNpcNameId();
      if( name != 1647 && name != 1648 ) continue;
      auto& flight = w.feathers[ plume->getId() ];
      if( !flight.born )
      {
        flight.born = flight.move = now;
        flight.expire = now + 22000;
        plume->setFlag( Entity::AutoAttackDisabled | Entity::Immobile );
      }
      // Before Blast the feathers fly to the rocks. Spread each group
      // between surviving targets instead of chasing the highest enmity.
      if( !w.blast )
      {
        const auto dt = std::min< uint64_t >( now - flight.move, 200 );
        flight.move = now;
        if( !alive( fight.getBNpc( flight.destination ) ) )
        {
          for( unsigned i = 0; i < w.pillars.size(); ++i )
          {
            const auto& pillar = w.pillars[ ( plume->getLayoutId() + i ) % w.pillars.size() ];
            if( alive( pillar.rock ) )
            {
              flight.destination = pillar.rock->getLayoutId();
              break;
            }
          }
        }
        if( auto rock = fight.getBNpc( flight.destination ); dt && alive( rock ) &&
            !plume->hasStatusEffectByFlag( Common::StatusEffectFlag::LockMovement ) &&
            !plume->hasStatusEffectByFlag( Common::StatusEffectFlag::LockControl ) )
        {
          auto delta = rock->getPos() - plume->getPos();
          const float length = distance( plume->getPos(), rock->getPos() );
          if( length > 2.f )
            travel( plume, plume->getPos() + delta * ( std::min( length - 2.f, dt * 0.0028f ) / length ),
                    std::atan2( delta.x, delta.z ), now );
        }
      }
      if( now < flight.expire || plume->getCurrentAction() ) continue;
      const bool satin = name == 1648;
      if( satin ? signal( plume, 1389, plume ) :
          actions.handleTargetedAction( *plume, 1388, plume->getId(), 0, 160 ) )
      {
        record( satin ? 1389 : 1388 );
        if( satin )
          for( const auto& player : party )
            status( player, 3, 5000, true );
        w.feathers.erase( plume->getId() );
        plume->takeDamage( plume->getHp(), false );
      }
    }

    if( !finished( 1385 ) ) return;
    if( !w.blast )
    {
      // Reset the opening rotation at the impact. Both 3.3 pulls have
      // Friction at +8.5, Downburst at +19, Wheel at +25 and Slipstream
      // at +48, even though their Aerial Blasts are 19 seconds apart.
      w.blast = now;
      const auto& rules = fight.m_definition.actions.at( boss->getBNpcNameId() );
      for( size_t i = 0; i < rules.size(); ++i )
      {
        const auto id = rules[ i ].rotation.front();
        if( id < 1379 || id > 1382 ) continue;
        constexpr unsigned offsets[] = { 8500, 19000, 25400, 48500 };
        fight.m_actionStates[ ( static_cast< uint64_t >( boss->getId() ) << 32 ) | i ].due = now + offsets[ id - 1379 ];
      }
    }
    // The longer 3.3 pull reaches the Eye. Repeat the later cycle for
    // slower groups, alternating the sisters' approach at each summon.
    const auto elapsed = now - w.blast;
    const auto cycle = static_cast< unsigned >( elapsed / 200000 );
    const auto phase = elapsed % 200000;
    if( phase >= 98000 && w.talkCycle != cycle + 1 )
    {
      w.talkCycle = cycle + 1;
      announce( 2118 );
    }
    if( phase >= 137000 && w.eyeCycle != cycle + 1 )
    {
      w.eyeCycle = cycle + 1;
      announce( 2119 );
    }
    const auto first = 4261631u, second = 4261632u;
    const auto sisterA = fight.getBNpc( first ), sisterB = fight.getBNpc( second );
    const auto oldSistersGone = !alive( sisterA ) && !alive( sisterB );
    const auto next = w.sisters + 1;
    const auto pairAt = w.blast + static_cast< uint64_t >( ( next - 1 ) / 2 ) * 200000 +
                        ( next % 2 ? 44300 : 148000 );
    // Healing first shows up at +47.3/+47.4, but the sisters' first
    // Downbursts are at +54.0/+55.2. Link them before they start moving.
    const auto radius = next % 2 ? 21.7f : 11.5f;
    // Hits already place Garuda on the south rim by +41.2/+44.4 s.
    // Leave the tank time to close the gap before the native cone cast.
    const auto landAt = pairAt - ( next % 2 ? 800 : 0 );
    using Approach = Wind::Approach;
    if( w.approach == Approach::Waiting && now + 2600 >= landAt && oldSistersGone &&
        w.pair == Wind::Pair::Absent &&
        !boss->getCurrentAction() && !motion.action && !transition && !w.song &&
        !w.jumpFlags && !w.returning )
    {
      w.approach = Approach::Flying;
      w.stageAt = now + 1500;
      w.stageFlags = ( Entity::Immobile | Entity::TurningDisabled | Entity::AutoAttackDisabled |
                       Entity::Untargetable ) & ~boss->getFlags();
      boss->setFlag( w.stageFlags );
      playTimeline( 1415 );
      battleTalk( 3704 );
      if( next == 1 )
      {
        // A regular Friction or Downburst would otherwise come due during
        // Slipstream. The two pulls resume them at +54-56 and +58-59 s.
        const auto& rules = fight.m_definition.actions.at( boss->getBNpcNameId() );
        for( size_t i = 0; i < rules.size(); ++i )
        {
          const auto id = rules[ i ].rotation.front();
          if( id == 1379 || id == 1380 )
            fight.m_actionStates[ ( static_cast< uint64_t >( boss->getId() ) << 32 ) | i ].due =
              w.blast + ( id == 1379 ? 54700 : 58400 );
        }
      }
    }
    if( w.approach == Approach::Flying && now >= w.stageAt )
    {
      boss->setRot( 3.14159265f );
      boss->warpTo( center + Point{ 0.f, 0.f, radius } );
      playTimeline( 1416 );
      w.approach = Approach::Landing;
      w.stageAt = now + 1100;
    }
    if( w.approach == Approach::Landing && now >= w.stageAt )
    {
      boss->removeFlag( w.stageFlags & ~Entity::Immobile );
      w.stageFlags &= Entity::Immobile;
      w.approach = Approach::Ready;
    }
    if( w.approach == Approach::Ready && now >= pairAt && oldSistersGone )
    {
      w.approach = Approach::Waiting;
      w.sisters = next;
      auto& rng = Common::Service< Common::Random::RNGMgr >::ref();
      w.green = rng.getRandGenerator< unsigned >( 0, 1 ).next() ? second : first;
      w.red = w.green == first ? second : first;
      for( const auto layout : { first, second } )
      {
        auto pos = center + Point{ layout == first ? -radius : radius, 0, 0 };
        const auto facing = layout == first ? 1.57079633f : -1.57079633f;
        auto target = boss->hateListGetHighest();
        if( layout == w.red )
          for( const auto& member : party )
            if( member != target && member->getRole() == Common::Role::Tank )
            {
              target = member;
              break;
            }
        if( auto sister = fight.spawnParticipant( layout, 0, 0, 0, &pos, facing, target ) )
          sister->setFlag( Entity::Immobile | Entity::TurningDisabled | Entity::AutoAttackDisabled );
      }
      w.shriekAt = now + 47300;
      w.shriekStarted = {};
      w.pair = Wind::Pair::Arriving;
      w.pairAt = now + 5200;
      w.healAt = now + 3000;
      if( alive( fight.getBNpc( w.green ) ) )
        notice( w.green == first ? "Chirada is healing Garuda!" : "Suparna is healing Garuda!" );
    }
    if( w.pair != Wind::Pair::Absent )
    {
      const auto left = fight.getBNpc( first ), right = fight.getBNpc( second );
      // In the longer pull the survivors regroup at the center before
      // their simultaneous Shriek. The cast starts at Blast +91.6 s.
      using Pair = Wind::Pair;
      auto animate = []( const Enemy& sister, uint32_t timeline ) {
        Network::Util::Packet::sendActorControl( sister->getInRangePlayerIds(), sister->getId(),
          Network::ActorControl::PlayCharacterActionTimeline, timeline );
      };
      if( w.pair == Pair::Arriving && now >= w.pairAt )
      {
        boss->removeFlag( w.stageFlags );
        w.stageFlags = 0;
        for( const auto& sister : { left, right } )
          if( alive( sister ) )
            sister->removeFlag( Entity::Immobile | Entity::TurningDisabled | Entity::AutoAttackDisabled );
        w.pair = Pair::Fighting;
      }
      if( w.pair == Pair::Fighting && now + 2600 >= w.shriekAt )
      {
        for( const auto& sister : { left, right } )
        {
          if( !alive( sister ) ) continue;
          sister->setFlag( Entity::Immobile | Entity::TurningDisabled | Entity::AutoAttackDisabled );
          if( auto cast = sister->getCurrentAction() ) cast->interrupt();
          animate( sister, 1415 );
        }
        w.pair = Pair::Departing;
        w.pairAt = now + 1500;
      }
      else if( w.pair == Pair::Departing && now >= w.pairAt )
      {
        for( const auto& sister : { left, right } )
        {
          if( !alive( sister ) ) continue;
          sister->warpTo( center );
          animate( sister, 1416 );
        }
        w.pair = Pair::Landing;
        w.pairAt = now + 1100;
      }
      if( now >= w.healAt && alive( fight.getBNpc( w.green ) ) )
      {
        boss->heal( boss->getMaxHp() / 100 );
        w.healAt = now + 3000;
      }
      auto power = boss->getStatusEffectById( 443 );
      if( alive( fight.getBNpc( w.red ) ) && !power )
      {
        status( boss, 443, 0 );
        if( auto buff = boss->getStatusEffectById( 443 ) )
          buff->setModifier( Common::ParamModifier::DamageDealtPercent, 20 );
      }
      else if( power && !alive( fight.getBNpc( w.red ) ) )
        remove( boss, 443 );
      if( w.pair == Pair::Landing && now >= w.pairAt )
      {
        // Retry only the sister whose cast was rejected. A control
        // effect must neither duplicate the other cast nor stall the Eye.
        const std::array< Enemy, 2 > sisters{ left, right };
        bool pendingCast = false;
        for( size_t i = 0; i < sisters.size(); ++i )
        {
          const auto& sister = sisters[ i ];
          if( !alive( sister ) || w.shriekStarted[ i ] ) continue;
          if( actions.handleTargetedAction( *sister, 1384, sister->getId(), 0, 1500 ) )
          {
            record( 1384 );
            w.shriekStarted[ i ] = true;
          }
          else
            pendingCast = true;
        }
        if( !pendingCast || now >= w.pairAt + 2000 )
        {
          w.pair = Pair::Casting;
          w.pairAt = now + 4000;
        }
      }
      if( ( !alive( left ) && !alive( right ) ) || ( w.pair == Pair::Casting && now >= w.pairAt ) )
      {
        for( const auto& sister : { left, right } )
          if( alive( sister ) ) vanish( sister );
        if( boss->getStatusEffectById( 443 ) ) remove( boss, 443 );
        if( w.stageFlags ) boss->removeFlag( w.stageFlags );
        w.stageFlags = 0;
        w.pair = Pair::Absent;
        w.green = w.red = 0;
        // Keep the summon count. The next pair belongs to the Eye.
      }
    }
    // The surviving late pairs detonate at Blast +131.7, +136.7 and
    // +141.7. Infer the same spacing for the final pair. Give every
    // new actor a full fuse even if a server tick was late.
    constexpr uint32_t plumeLayouts[] = {
      4261629u, 4261625u, 4261626u, 72000601u, 72000602u, 72000603u, 72000604u, 72000605u
    };
    if( w.plumeWave < cycle * 4 ) w.plumeWave = cycle * 4;
    while( w.plumeWave < ( cycle + 1 ) * 4 )
    {
      const auto waveIndex = w.plumeWave % 4;
      if( phase < 113000 + 5000 * waveIndex ) break;
      if( !waveIndex )
      {
        announce( 2120 );
        notice( "Destroy the Satin Plume before Thermal Tumult!" );
      }
      for( const auto index : { waveIndex, waveIndex + 4 } )
      {
        const auto layout = plumeLayouts[ index ];
        const float angle = index * 0.7853982f;
        auto pos = center + Point{ 17.f * std::sin( angle ), 0, 17.f * std::cos( angle ) };
        fight.spawnParticipant( layout, 0, 0, 0, &pos, angle, boss->hateListGetHighest() );
        if( auto plume = fight.getBNpc( layout ); alive( plume ) )
        {
          w.feathers[ plume->getId() ] = { now, now, now + 18700, 0 };
          plume->setFlag( Entity::AutoAttackDisabled );
        }
      }
      ++w.plumeWave;
    }
    // Four independent sources at +0/+2/+4/+6 s. The fourth and the
    // next first cast coincide. Do not advance lanes from a hit count.
    if( phase >= 16000 && phase < 98000 )
    {
      const auto pulse = static_cast< unsigned >( ( phase - 16000 ) / 2000 );
      if( w.pulse != cycle * 100 + pulse + 1 )
      {
        w.pulse = cycle * 100 + pulse + 1;
        const auto lane = [&]( unsigned i ) {
          const float angle = i * 1.57079633f;
          circle( 1386, center + Point{ 14.f * std::sin( angle ), 0, 14.f * std::cos( angle ) }, 115 );
        };
        // The fourth source stops first, leaving an exit to the west.
        if( pulse && pulse % 3 == 0 && phase < 86000 ) lane( 3 );
        lane( pulse % 3 );
      }
    }
    else if( phase >= 106700 && phase < 132000 )
    {
      const unsigned pulse = static_cast< unsigned >( ( phase - 106700 ) / 2000 );
      if( w.rotation != cycle * 100 + pulse + 1 )
      {
        w.rotation = cycle * 100 + pulse + 1;
        // The rotating pairs fire at 0, 4 and 8 seconds of each
        // twelve-second cycle. A seventh source pulses between them.
        const auto lane = [&]( float angle ) {
          circle( 1386, center + Point{ 12.f * std::sin( angle ), 0, 12.f * std::cos( angle ) }, 115 );
        };
        const float heading = pulse * 0.5235988f;
        if( pulse % 2 == 0 )
        {
          lane( heading );
          lane( heading + 3.14159265f );
        }
        if( pulse && pulse % 3 == 0 ) lane( heading + 1.57079633f );
      }
    }
    else if( phase >= 137000 )
    {
      seek( center, 10.f );
      if( phase >= 140000 && due( 1387, 0, 5000 ) )
        circle( 1387, center, 1380 );
    }
  }
}
