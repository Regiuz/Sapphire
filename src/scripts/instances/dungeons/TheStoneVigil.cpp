#include <ScriptObject.h>
#include <Territory/InstanceContent.h>
#include <Actor/EventObject.h>
#include <Territory/Dungeon.h>
#include <Actor/Player.h>
#include <Actor/BNpc.h>
#include <Encounter/Encounter.h>
#include <Util/UtilMath.h>

using namespace Sapphire;

class TheStoneVigil : public Sapphire::ScriptAPI::InstanceContentScript
{
public:
  TheStoneVigil() : Sapphire::ScriptAPI::InstanceContentScript( 11 )
  { }

  void onInit( InstanceContent& instance ) override
  {
    Entity::EventObjectPtr pEObj;

    pEObj = instance.addEObj( "Entrance", 2001869, 4239670, 4239683, 5, { -0.000510f, 3.949623f, 307.392395f }, 2.000000f, 0.000000f, 0 );
    // States -> vf_lock_on (id: 11) vf_lock_of (id: 12)
    pEObj->addCollisionBox( { -0.000510, 11.949623, 305.892395 }, -0.000000, 2.600000, 16.000000, 0.125000 );
    pEObj->addCollisionBox( { 0.019095, 11.949623, 308.892395 }, -0.000000, 2.600000, 16.000000, 0.125000 );
    pEObj->addCollisionBox( { 5.999490, 11.949623, 307.394348 }, -1.570451, 2.600000, 16.000000, 0.125000 );
    pEObj->addCollisionBox( { -6.000510, 11.949623, 307.397888 }, -1.570451, 2.600000, 16.000000, 0.125000 );
    pEObj->addCollisionBox( { -4.200510, 11.949623, 306.342407 }, -0.785398, 2.800000, 16.000000, 0.125000 );
    pEObj->addCollisionBox( { 4.199490, 11.949623, 308.442383 }, -0.785398, 2.800000, 16.000000, 0.125000 );
    pEObj->addCollisionBox( { 4.199490, 11.949623, 306.342407 }, 0.785398, 2.800000, 16.000000, 0.125000 );
    pEObj->addCollisionBox( { -4.200510, 11.949623, 308.442383 }, 0.785398, 2.800000, 16.000000, 0.125000 );
    pEObj = instance.addEObj( "Exit", 2001871, 4239710, 4239714, 4, { 0.004404f, 0.076945f, -268.716095f }, 1.000000f, 0.000000f, 0 );
    // States -> vf_htras1_on (id: 2) vf_htras1_of (id: 3)
    pEObj = instance.addEObj( "sgvf_w_lvd_b0118_r1d1", 2001873, 4239720, 4239721, 4, { -0.625671f, 3.829956f, 136.461395f }, 0.991760f, 0.000048f, 0 );
    // States -> vf_bextwall_on (id: 3) vf_bextwall_of (id: 4)
    pEObj->addCollisionBox( { -0.625524, 6.904413, 136.461243 }, 0.000048, 7.438202, 3.272809, 0.743820 );
    pEObj = instance.addEObj( "sgvf_w_lvd_b0118", 2001875, 4239782, 4239792, 4, { 20.559681f, 3.949919f, -80.277771f }, 0.991760f, 0.000048f, 0 );
    // States -> vf_bextwall_on (id: 3) vf_bextwall_of (id: 4)
    pEObj->addCollisionBox( { 20.559799, 6.429320, -80.277893 }, 0.000048, 7.438202, 3.967041, 0.743820 );
    pEObj = instance.addEObj( "sgvf_w_lvd_b0118_r1d1_1", 2001877, 4239838, 4239846, 4, { 0.816688f, 4.854907f, -223.199707f }, 1.000000f, 0.000000f, 0 );
    // States -> vf_bextwall_on (id: 3) vf_bextwall_of (id: 4)
    pEObj->addCollisionBox( { 0.816688, 7.954907, -223.199707 }, -0.000000, 7.500000, 3.300000, 0.750000 );
    pEObj = instance.addEObj( "Shortcut", 2000700, 0, 4240026, 4, { 3.484173f, 4.000121f, 298.130005f }, 1.000000f, 0.000000f, 0 );
    pEObj = instance.addEObj( "sgbg_r1d1_t1_fwal1", 2001878, 4239736, 4240037, 4, { 0.228821f, 3.982544f, 95.231567f }, 0.991760f, 0.000048f, 0 );
    // States -> fire_on (id: 4) fire_of (id: 5)
    pEObj->addCollisionBox( { 0.229106, 9.933105, 95.231285 }, 0.000048, 0.495880, 5.950562, 8.925843 );
    pEObj = instance.addEObj( "sgbg_r1d1_t1_fwal1_1", 2001879, 4239917, 4240042, 4, { -0.137390f, -0.076355f, -90.104553f }, 0.991760f, 0.000048f, 0 );
    // States -> fire_on (id: 4) fire_of (id: 5)
    pEObj->addCollisionBox( { -0.137105, 5.874207, -90.104836 }, 0.000048, 0.495880, 5.950562, 8.925843 );
    pEObj = instance.addEObj( "Strongroomgate", 2001880, 4172415, 4240048, 4, { -0.022534f, 4.052033f, -215.388901f }, 1.000000f, 0.000000f, 0 );
    pEObj->addCollisionBox( { -0.022534, 9.761241, -215.207779 }, -0.000000, 3.686100, 6.280203, 0.195270 );
    pEObj = instance.addEObj( "Bertha", 2001884, 0, 4240186, 4, { 56.748291f, 4.989685f, -86.472900f }, 0.991760f, 1.040362f, 0 );
    pEObj = instance.addEObj( "Bertha_1", 2001885, 0, 4240187, 4, { 58.899940f, 4.989685f, -79.857857f }, 0.991760f, 1.535637f, 0 );
    pEObj = instance.addEObj( "Bertha_2", 2001886, 0, 4240188, 4, { 56.935600f, 5.003687f, -73.150261f }, 0.991760f, 1.076136f, 0 );

    instance.getDungeon().load( "stoneVigil" );
  }

  void onTalk( InstanceContent& instance, Entity::Player& player, Entity::EventObject& eobj, uint32_t eventId ) override
  {
    // Each cannon faces a different window. Fire only at the dragon in its lane.
    const std::pair< const char*, uint32_t > lanes[] = {
      { "Bertha", 4240177 }, { "Bertha_1", 4240179 }, { "Bertha_2", 4240180 }
    };
    for( const auto& [ name, layout ] : lanes )
    {
      if( eobj.getName() != name )
        continue;
      auto fight = instance.getEncounter( "Koshchei" );
      if( !fight || fight->getStatus() != World::Encounter::EncounterStatus::ACTIVE ||
          !instance.isPlayerBound( player.getId() ) || !player.isAlive() ||
          Common::Util::distance( player.getPos(), eobj.getPos() ) > 7.f )
        return;
      if( auto dragon = fight->getBNpc( layout ); dragon && dragon->isAlive() )
        dragon->takeDamage( dragon->getHp(), true, player.getId() );
      return;
    }
    instance.getDungeon().interact( player, eobj );
  }
};

EXPOSE_SCRIPT( TheStoneVigil );
