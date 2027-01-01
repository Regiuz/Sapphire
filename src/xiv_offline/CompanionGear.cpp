#include "CompanionGear.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>

#include <Exd/ExdData.h>
#include <Logging/Logger.h>
#include "OfflineGear.h"
#include <Service.h>

#include "Actor/Player.h"
#include "Manager/LootTableMgr.h"
#include <set>
#include "Inventory/Item.h"
#include "Inventory/ItemContainer.h"

using namespace Sapphire;
using namespace Sapphire::World;
namespace OfflineGear = Sapphire::Common::OfflineGear;

namespace
{
  using namespace Sapphire::Common;
  constexpr uint16_t inventorySize = 4096;
  constexpr const char* slotNames[] = { "Weapon", "Off-hand", "Head", "Body", "Hands", "Waist", "Legs",
                                        "Feet", "Ears", "Neck", "Wrist", "Ring 1", "Ring 2", "Soul crystal" };

  auto& exd()
  {
    return Service< Data::ExdData >::ref();
  }

  int gearSlot( const Excel::Item& item )
  {
    if( item.Slot == MainTwoHandedWeapon )
      return MainHand;
    if( item.Slot == CharaSoulCrystal )
      return SoulCrystal;
    // Leave out sets that occupy more than one armour slot.
    if( item.Slot >= CharaMainHand && item.Slot <= CharaRing )
      return item.Slot - 1;
    return -1;
  }

  uint32_t starterWeapon( int job )
  {
    auto pJob = exd().getRow< Excel::ClassJob >( job );
    const auto& data = pJob->data();
    if( data.InitWeapon[ 0 ] )
      return data.InitWeapon[ 0 ];
    if( data.MainClass )
    {
      auto pClass = exd().getRow< Excel::ClassJob >( data.MainClass );
      if( pClass && pClass->data().InitWeapon[ 0 ] )
        return pClass->data().InitWeapon[ 0 ];
    }
    switch( static_cast< ClassJob >( job ) )
    {
      case ClassJob::Rogue:
      case ClassJob::Ninja:
        return 7952; // Weathered Daggers
      case ClassJob::Machinist:
        return 10462; // Steel-barreled Carbine
      case ClassJob::Darkknight:
        return 10400; // Steel Claymore
      case ClassJob::Astrologian:
        return 10524; // Star Globe
      default:
        return 0;
    }
  }

  // Expansion jobs start at 30 in the client. Keep the actual weapon, type,
  // model and swing delay, scaling only its stats below its normal equip level.
  class SyncedWeapon : public Item
  {
  public:
    SyncedWeapon( uint64_t uid, uint32_t id, uint8_t level ) : Item( uid, id )
    {
      m_itemLevel = level;
      for( auto& param : m_baseParam )
        param.value = param.value * level / 30;
      m_physicalDmg = m_physicalDmg * ( level + 9 ) / 39;
      m_magicalDmg = m_magicalDmg * ( level + 9 ) / 39;
      m_weaponDmg = m_physicalDmg ? m_physicalDmg : m_magicalDmg;
      m_autoAttackDmg = m_weaponDmg * m_delayMs / 3000.f;
    }
  };

  using Kit = OfflineGear::Kit;

  Kit startingKit( int job, int raceId, int gender )
  {
    auto pRace = exd().getRow< Excel::Race >( raceId );
    Kit kit{};
    if( !pRace || gender < 0 || gender > 1 )
      return kit;
    const auto& race = pRace->data();
    kit[ MainHand ] = starterWeapon( job );
    kit[ OffHand ] = 2219; // Square Maple Shield
    kit[ Head ] = 366; // Weathered Coif
    kit[ Body ] = race.Body[ gender ];
    kit[ Hands ] = race.Hand[ gender ];
    kit[ Waist ] = 1478; // Weathered Field Belt
    kit[ Legs ] = race.Leg[ gender ];
    kit[ Feet ] = race.Foot[ gender ];
    kit[ Ear ] = 15131;
    kit[ Neck ] = 15130;
    kit[ Wrist ] = 15132;
    kit[ Ring1 ] = kit[ Ring2 ] = 15133;
    kit[ SoulCrystal ] = exd().getRow< Excel::ClassJob >( job )->data().JobCrystalItemId;
    return kit;
  }

  Kit startingKit( const Entity::Player& member )
  {
    return startingKit( static_cast< int >( member.getClass() ), member.getLookAt( CharaLook::Race ),
                        member.getLookAt( CharaLook::Gender ) );
  }

  bool matchesJob( const Excel::Item& item, int job )
  {
    auto pCategory = exd().getRow< Excel::ClassJobCategory >( item.CondClassJob );
    return pCategory && pCategory->data().ClassJob[ job ];
  }

  bool matchesAppearance( const Excel::Item& item, const Entity::Player& member )
  {
    const auto race = member.getLookAt( CharaLook::Race );
    const auto gender = member.getLookAt( CharaLook::Gender );
    return race && race <= std::size( item.ConditionRace ) && item.ConditionRace[ race - 1 ] &&
           ( ( gender == 0 && item.ConditionMale ) || ( gender == 1 && item.ConditionFemale ) );
  }

  // Upgrade kits are shared by every character of the same job and level.
  bool isSharedUpgrade( const Excel::Item& item )
  {
    return !item.OnlyOne && item.ConditionMale && item.ConditionFemale &&
           std::all_of( std::begin( item.ConditionRace ), std::end( item.ConditionRace ), []( bool allowed ) { return allowed; } );
  }

  // Keep old inventory entries readable even when they no longer qualify for automatic kits.
  const std::map< uint32_t, const Excel::Item* >& catalogue()
  {
    static const auto items = [] {
      std::map< uint32_t, const Excel::Item* > result;
      static const auto rows = exd().getRows< Excel::Item >();
      for( const auto& [ id, pRow ] : rows )
      {
        const auto& item = pRow->data();
        const int slot = gearSlot( item );
        if( slot < 0 || slot == SoulCrystal || item.EquipLevel < 2 || item.EquipLevel > MAX_PLAYER_LEVEL ||
            item.Rarity != 1 || item.EquipPvPRank || item.CondGrandCompany ||
            !item.Price || !item.Level || ( slot == MainHand && ( !item.ModelId || !item.AttackInterval ) ) )
          continue;
        if( item.Level > ( item.EquipLevel < 50 ? item.EquipLevel + 4 : 115 + ( item.EquipLevel - 50 ) * 4 ) )
          continue;
        bool combat = false;
        for( int i = 0; i < 6; ++i )
        {
          if( item.BonusType[ i ] >= 1 && item.BonusType[ i ] <= 6 && item.BonusValue[ i ] > 0 )
            combat = true;
        }
        if( combat && pRow->getString( item.Text.UIName ).find( "Dated " ) != 0 )
          result.emplace( id, &item );
      }
      return result;
    }();
    return items;
  }

  int score( const Excel::Item& item, BaseParam primary )
  {
    int main = 0;
    int vitality = 0;
    int strength = 0;
    for( int i = 0; i < 6; ++i )
    {
      if( item.BonusType[ i ] == static_cast< uint8_t >( primary ) )
        main = item.BonusValue[ i ];
      if( item.BonusType[ i ] == static_cast< uint8_t >( BaseParam::Vitality ) )
        vitality = item.BonusValue[ i ];
      if( item.BonusType[ i ] == static_cast< uint8_t >( BaseParam::Strength ) )
        strength = item.BonusValue[ i ];
    }
    if( primary == BaseParam::Vitality )
    {
      // Tanks prefer Vitality, with Strength as a secondary stat and fallback for pieces without Vitality.
      if( !vitality && !strength )
        return 0;
      const int tankMain = vitality ? vitality : strength;
      return item.Damage * 200 + tankMain * 100 + vitality * 20 + ( vitality ? strength * 10 : 0 ) +
             item.Level + item.Defense + item.MagicDefense;
    }
    if( !main && !vitality )
      return 0;
    const bool caster = primary == BaseParam::Intelligence || primary == BaseParam::Mind;
    const auto damage = caster ? item.MagicDamage : item.Damage;
    return damage * 200 + main * 100 + vitality * 20 + item.Level + item.Defense + item.MagicDefense;
  }

  // Chara::getPrimaryStat() derives a BaseParam from the ClassJob role id.
  BaseParam primaryStat( const Entity::Player& member )
  {
    switch( member.getRole() )
    {
      case Role::Tank:
        return BaseParam::Vitality;
      case Role::Melee:
        if( member.getClass() == ClassJob::Rogue || member.getClass() == ClassJob::Ninja )
          return BaseParam::Dexterity;
        return BaseParam::Strength;
      case Role::RangedPhysical:
        return BaseParam::Dexterity;
      case Role::RangedMagical:
        return BaseParam::Intelligence;
      case Role::Healer:
        return BaseParam::Mind;
      default:
        return member.getPrimaryStat();
    }
  }

  const Kit& upgrades( const Entity::Player& member, int level )
  {
    // All players share the same 3.3 item data. Compute each job/tier once.
    static std::map< std::pair< int, int >, Kit > kits;
    const auto job = static_cast< int >( member.getClass() );
    auto [ it, inserted ] = kits.try_emplace( std::make_pair( job, level ), Kit{} );
    auto& kit = it->second;
    if( !inserted )
      return kit;
    std::array< int, SoulCrystal + 1 > best{};
    for( const auto& [ id, pItem ] : catalogue() )
    {
      if( pItem->EquipLevel > level || !isSharedUpgrade( *pItem ) || !matchesJob( *pItem, job ) )
        continue;
      const auto slot = gearSlot( *pItem );
      const auto value = score( *pItem, primaryStat( member ) );
      if( value > best[ slot ] )
      {
        best[ slot ] = value;
        kit[ slot ] = id;
      }
    }
    kit[ Ring2 ] = kit[ Ring1 ];
    return kit;
  }

  const std::set< uint32_t >& dungeonGear()
  {
    static const auto pieces = [] {
      const auto ids = Common::Service< World::Manager::LootTableMgr >::ref().getDungeonGear();
      return std::set< uint32_t >( ids.begin(), ids.end() );
    }();
    return pieces;
  }

  bool available( uint32_t id, int slot, const Kit& starter, const Entity::Player& member )
  {
    if( !id || slot < 0 || slot > SoulCrystal )
      return false;
    auto pRow = exd().getRow< Excel::Item >( id );
    if( !pRow || !matchesAppearance( pRow->data(), member ) )
      return false;
    if( starter[ slot ] == id && slot != OffHand )
      return true;

    const auto& item = pRow->data();
    if( starter[ slot ] != id && !dungeonGear().count( id ) && !( catalogue().count( id ) && isSharedUpgrade( item ) ) )
      return false;
    return item.EquipLevel <= member.getLevel() && matchesJob( item, static_cast< int >( member.getClass() ) );
  }
}// namespace

void CompanionGear::exportCatalogue( const std::string& path )
{
  using namespace Sapphire::Common;
  // Keep the kit selection revision separate from the launcher's catalogue format.
  constexpr uint32_t kitRevision = 4;
  OfflineGear::Catalogue data;
  {
    std::ifstream cache( path );
    uint32_t revision = 0;
    if( cache && data.load( cache ) && cache >> revision && revision == kitRevision )
      return;
    data = {};
  }

  auto pMember = Entity::make_Player();
  for( int job = 1; job <= static_cast< int >( ClassJob::Astrologian ); ++job )
  {
    if( job > static_cast< int >( ClassJob::Thaumaturge ) && job < static_cast< int >( ClassJob::Paladin ) )
      continue;
    pMember->setClassJob( static_cast< ClassJob >( job ) );
    for( int race = 1; race <= 6; ++race )
    {
      for( int gender = 0; gender <= 1; ++gender )
      {
        auto kit = startingKit( job, race, gender );
        if( !matchesJob( exd().getRow< Excel::Item >( kit[ OffHand ] )->data(), job ) )
          kit[ OffHand ] = 0;
        data.kits[ data.starterKey( job, race, gender ) ] = kit;
      }
    }
    for( int level = 5; level <= MAX_PLAYER_LEVEL; level += 5 )
      data.kits[ data.tierKey( job, level ) ] = upgrades( *pMember, level );
  }

  std::set< uint32_t > pieces;
  for( const auto& [ key, kit ] : data.kits )
    for( auto id : kit )
      if( id )
        pieces.insert( id );

  // Preserve items from older kits in the launcher even if another piece now ranks higher.
  for( const auto& [ id, pItem ] : catalogue() )
    pieces.insert( id );

  pieces.insert( dungeonGear().begin(), dungeonGear().end() );
  for( auto id : pieces )
  {
    auto pRow = exd().getRow< Excel::Item >( id );
    if( !pRow || gearSlot( pRow->data() ) < 0 )
      continue;
    const auto& item = pRow->data();
    auto& piece = data.pieces[ id ];
    piece.name = pRow->getString( item.Text.UIName );
    piece.name.erase( piece.name.find_last_not_of( " " ) + 1 );
    piece.slot = gearSlot( item );
    piece.oneHanded = item.Slot == CharaMainHand;
    piece.itemLevel = item.Level;
    piece.level = item.EquipLevel;
    piece.reward = dungeonGear().count( id ) != 0;
    const bool selectable = piece.reward || ( catalogue().count( id ) && isSharedUpgrade( item ) );
    for( int job = 1; job <= static_cast< int >( ClassJob::Astrologian ); ++job )
    {
      if( job > static_cast< int >( ClassJob::Thaumaturge ) && job < static_cast< int >( ClassJob::Paladin ) )
        continue;
      if( selectable && matchesJob( item, job ) )
        piece.jobs |= 1ULL << job;
      pMember->setClassJob( static_cast< ClassJob >( job ) );
      piece.rank.at( job ) = score( item, primaryStat( *pMember ) );
    }
    static const std::map< int, std::string > labels{
            { 1, "STR" },
            { 2, "DEX" },
            { 3, "VIT" },
            { 4, "INT" },
            { 5, "MND" },
            { 6, "PIE" },
            { 19, "Parry" },
            { 22, "ACC" },
            { 27, "Crit" },
            { 44, "DET" },
            { 45, "SkS" },
            { 46, "SpS" } };
    auto add = [ & ]( const std::string& name, int value ) {
      if( value )
        piece.stats += ( piece.stats.empty() ? "" : "   " ) + name + " " + std::to_string( value );
    };
    add( "DMG", item.Damage );
    add( "Magic", item.MagicDamage );
    add( "DEF", item.Defense );
    add( "MDEF", item.MagicDefense );
    for( int i = 0; i < 6; ++i )
    {
      auto it = labels.find( item.BonusType[ i ] );
      if( it != labels.end() )
        add( it->second, item.BonusValue[ i ] );
    }
  }
  std::ofstream out( path + ".tmp" );
  data.save( out );
  out << kitRevision << '\n';
  out.close();
  std::error_code ec;
  if( out )
    std::filesystem::rename( path + ".tmp", path, ec );
  if( !out || ec )
    Logger::error( "Cannot cache launcher equipment catalogue {}", path );
}

bool CompanionGear::reloadChoices( int job )
{
  std::ifstream input( m_path + "-" + std::to_string( job ) + ".outfit" );
  OfflineGear::Choices choices;
  if( !input || !OfflineGear::read( input, choices ) )
    return false;
  auto text = OfflineGear::write( choices );
  if( text == m_lastChoices )
    return false;
  std::vector< uint32_t > items;
  for( const auto& pItem : m_items )
    items.push_back( pItem->getId() );
  Outfit outfit{};
  for( size_t slot = 0; slot < choices.size(); ++slot )
  {
    auto number = OfflineGear::findItem( items, choices[ slot ] );
    if( !number )
      continue;
    auto index = gearSlot( exd().getRow< Excel::Item >( choices[ slot ].id )->data() );
    if( index == slot || ( index == Common::Ring1 && slot == Common::Ring2 ) )
      outfit[ slot ] = number;
  }
  m_lastChoices = text;
  if( outfit == m_choices[ job ] )
    return false;
  m_choices[ job ] = outfit;
  m_dirty = true;
  return true;
}

bool CompanionGear::saveChoices( int job, const Outfit& outfit )
{
  std::vector< uint32_t > items;
  for( const auto& pItem : m_items )
    items.push_back( pItem->getId() );
  OfflineGear::Choices choices;
  for( size_t slot = 0; slot < outfit.size(); ++slot )
    choices[ slot ] = OfflineGear::identify( items, outfit[ slot ] );
  auto text = OfflineGear::write( choices );
  auto path = m_path + "-" + std::to_string( job ) + ".outfit";
  std::ofstream out( path + ".tmp" );
  out << text;
  out.close();
  std::error_code ec;
  if( out )
    std::filesystem::rename( path + ".tmp", path, ec );
  if( !out || ec )
    return false;
  m_lastChoices = text;
  m_choices[ job ] = outfit;
  m_dirty = true;
  return true;
}

bool CompanionGear::load( const std::string& path, uint64_t ownerId, size_t slot )
{
  *this = CompanionGear{};
  m_path = path;
  // These IDs belong only to the local actor, never the character item tables.
  m_idBase = 0x6000000000000000ULL | ( ( ownerId & 0xffffffffULL ) << 16 ) | ( slot << 12 );
  std::error_code ec;
  if( !std::filesystem::exists( path, ec ) )
    return !ec;

  std::ifstream file( path );
  std::string header;
  size_t count = 0;
  size_t choices = 0;
  if( !( file >> header >> count >> choices ) ||
      ( header != "XIVGEAR1" && header != "XIVGEAR2" ) || count > inventorySize || choices > inventorySize )
    return false;
  if( header == "XIVGEAR2" && !( file >> m_job >> m_level ) )
    return false;
  for( size_t i = 0; i < count; ++i )
  {
    uint32_t id = 0;
    if( !( file >> id ) || !id )
      return false;
    auto pItem = exd().getRow< Excel::Item >( id );
    if( !pItem || gearSlot( pItem->data() ) < 0 )
      return false;
    m_items.push_back( make_Item( m_idBase + i, id ) );
  }
  for( size_t i = 0; i < choices; ++i )
  {
    int job = 0;
    int index = 0;
    uint16_t number = 0;
    if( !( file >> job >> index >> number ) || job < 1 || job > static_cast< int >( Common::ClassJob::Astrologian ) ||
        index < 0 || index > Common::SoulCrystal || !number || number > count )
      return false;
    const auto slotId = gearSlot( exd().getRow< Excel::Item >( m_items[ number - 1 ]->getId() )->data() );
    if( slotId != index && !( slotId == Common::Ring1 && index == Common::Ring2 ) )
      return false;
    m_choices[ job ][ index ] = number;
  }
  return ( file >> std::ws ).eof();
}

void CompanionGear::save()
{
  if( m_path.empty() || !m_dirty )
    return;

  std::ostringstream choices;
  size_t count = 0;
  for( const auto& [ job, outfit ] : m_choices )
  {
    for( size_t slot = 0; slot < outfit.size(); ++slot )
    {
      if( !outfit[ slot ] )
        continue;
      choices << job << ' ' << slot << ' ' << outfit[ slot ] << '\n';
      ++count;
    }
  }

  auto temp = m_path + ".tmp";
  std::ofstream file( temp, std::ios::trunc );
  file << "XIVGEAR2 " << m_items.size() << ' ' << count << ' ' << m_job << ' ' << m_level << '\n';
  for( const auto& pItem : m_items )
    file << pItem->getId() << '\n';
  file << choices.str();
  file.close();
  std::error_code ec;
  if( file )
    std::filesystem::rename( temp, m_path, ec );
  if( !file || ec )
  {
    Logger::error( "Failed to save companion inventory {}", m_path );
    return;
  }
  m_dirty = false;
}

uint16_t CompanionGear::acquire( uint32_t id, bool secondRing )
{
  auto matches = [ id ]( const ItemPtr& pItem ) { return pItem->getId() == id; };
  auto it = std::find_if( m_items.begin(), m_items.end(), matches );
  if( secondRing && it != m_items.end() )
    it = std::find_if( it + 1, m_items.end(), matches );
  if( it != m_items.end() )
    return static_cast< uint16_t >( it - m_items.begin() + 1 );
  if( m_items.size() >= inventorySize )
    return 0;
  m_items.push_back( make_Item( m_idBase + m_items.size(), id ) );
  m_dirty = true;
  return static_cast< uint16_t >( m_items.size() );
}

bool CompanionGear::isUpgrade( Entity::Player& member, uint32_t itemId ) const
{
  auto pRow = exd().getRow< Excel::Item >( itemId );
  if( !m_pEquipped || !pRow || !dungeonGear().count( itemId ) || m_items.size() >= inventorySize ||
      std::any_of( m_items.begin(), m_items.end(), [ itemId ]( const auto& pItem ) { return pItem->getId() == itemId; } ) )
    return false;
  const auto& item = pRow->data();
  int slot = gearSlot( item );
  if( slot < 0 || slot >= Common::SoulCrystal || item.EquipLevel > member.getLevel() || !matchesAppearance( item, member ) ||
      !matchesJob( item, static_cast< int >( member.getClass() ) ) )
    return false;
  auto pOld = m_pEquipped->getItem( static_cast< uint16_t >( slot ) );
  auto primary = primaryStat( member );
  return score( item, primary ) > ( pOld ? score( exd().getRow< Excel::Item >( pOld->getId() )->data(), primary ) : 0 );
}

bool CompanionGear::receive( Entity::Player& member, uint32_t itemId )
{
  if( !isUpgrade( member, itemId ) || !acquire( itemId ) )
    return false;
  save();
  if( !m_dirty )
    return true;
  m_items.pop_back();
  return false;
}

void CompanionGear::equip( Entity::Player& member )
{
  using namespace Sapphire::Common;
  const auto starter = startingKit( member );
  const int job = static_cast< int >( member.getClass() );
  std::vector< Kit > kits{ starter };
  for( int level = 5; level <= member.getLevel(); level += 5 )
    kits.push_back( upgrades( member, level ) );
  std::vector< uint32_t > owned;
  for( const auto& pItem : m_items )
    if( dungeonGear().count( pItem->getId() ) )
      owned.push_back( pItem->getId() );
  kits.push_back( OfflineGear::rewardKit( kits, owned, [ & ]( uint32_t id, bool reward ) {
    auto pItem = exd().getRow< Excel::Item >( id );
    if( !pItem )
      return std::make_pair( -1, 0 );
    const auto& item = pItem->data();
    const auto slot = gearSlot( item );
    return std::make_pair( slot, reward && !available( id, slot, starter, member ) ? 0 : score( item, primaryStat( member ) ) );
  } ) );
  auto allowed = [ & ]( uint16_t number, int slot ) {
    return available( m_items[ number - 1 ]->getId(), slot, starter, member );
  };
  auto oneHanded = [ & ]( uint16_t number ) {
    return number && m_items[ number - 1 ]->getSlot() == CharaMainHand;
  };
  auto grant = [ & ]( uint32_t id, int slot ) -> uint16_t {
    return available( id, slot, starter, member ) ? acquire( id, slot == Ring2 ) : 0;
  };
  auto outfit = OfflineGear::resolve( kits, m_choices[ job ], allowed, oneHanded, grant );
  if( !m_pEquipped || job != m_job )
  {
    m_lastChoices.clear();
    if( !m_path.empty() && reloadChoices( job ) )
      outfit = OfflineGear::resolve( kits, m_choices[ job ], allowed, oneHanded, grant );
  }
  if( m_job != job || m_level != member.getLevel() )
  {
    m_job = job;
    m_level = member.getLevel();
    m_dirty = true;
  }

  m_pEquipped = make_ItemContainer( GearSet0, static_cast< uint16_t >( outfit.size() ), "", false, false );
  m_pBag = make_ItemContainer( Bag0, inventorySize, "", false, false );
  for( uint16_t i = 0; i < m_items.size(); ++i )
  {
    auto slot = std::find( outfit.begin(), outfit.end(), i + 1 );
    auto pItem = m_items[ i ];
    if( slot == outfit.end() )
    {
      m_pBag->setItem( i, pItem );
      continue;
    }
    auto id = pItem->getId();
    if( slot == outfit.begin() && member.getLevel() < exd().getRow< Excel::Item >( id )->data().EquipLevel )
      pItem = std::make_shared< SyncedWeapon >( pItem->getUId(), id, member.getLevel() );
    m_pEquipped->setItem( static_cast< uint16_t >( slot - outfit.begin() ), pItem );
  }
  save();
}

bool CompanionGear::select( Entity::Player& member, uint32_t number, bool secondRing )
{
  using namespace Sapphire::Common;
  const auto job = static_cast< int >( member.getClass() );
  if( !number )
    return saveChoices( job, {} );
  if( number > m_items.size() )
    return false;
  auto id = m_items[ number - 1 ]->getId();
  auto slot = gearSlot( exd().getRow< Excel::Item >( id )->data() );
  if( !available( id, slot, startingKit( member ), member ) || ( secondRing && slot != Ring1 ) )
    return false;
  if( slot == OffHand && member.getEquippedWeapon()->getSlot() != CharaMainHand )
    return false;
  auto outfit = m_choices[ job ];
  if( slot == Ring1 )
  {
    if( secondRing )
      slot = Ring2;
    auto other = secondRing ? Ring1 : Ring2;
    if( outfit[ other ] == number )
      outfit[ other ] = 0;
  }
  outfit[ slot ] = static_cast< uint16_t >( number );
  return saveChoices( job, outfit );
}

std::vector< std::string > CompanionGear::describe( Entity::Player& member, bool bag, uint32_t page ) const
{
  std::vector< std::string > lines;
  const auto& items = ( bag ? m_pBag : m_pEquipped )->getItemMap();
  const size_t pageSize = bag ? 8 : std::size( slotNames );
  const size_t pages = std::max< size_t >( 1, ( items.size() + pageSize - 1 ) / pageSize );
  if( !page || page > pages )
    return { "Choose a page from 1 to " + std::to_string( pages ) + "." };
  std::ostringstream header;
  header << member.getName();
  if( bag )
    header << " - Bag " << page << "/" << pages << " (" << items.size() << " items)";
  else
    header << " - Equipment (average item level " << member.getItemLevel() << ")";
  lines.push_back( header.str() );
  size_t index = 0;
  for( const auto& [ slot, pItem ] : items )
  {
    if( index++ / pageSize != page - 1 )
      continue;
    auto pRow = exd().getRow< Excel::Item >( pItem->getId() );
    std::ostringstream line;
    line << "#" << pItem->getUId() - m_idBase + 1 << " " << slotNames[ bag ? gearSlot( pRow->data() ) : slot ]
         << " - " << pRow->getString( pRow->data().Text.UIName ) << " (i" << pItem->getItemLevel() << ")";
    lines.push_back( line.str() );
  }
  return lines;
}
