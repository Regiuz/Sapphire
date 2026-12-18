#include <ScriptObject.h>
#include <Territory/InstanceContent.h>
#include <Territory/Dungeon.h>
#include <Actor/EventObject.h>

using namespace Sapphire;

class TheNavelHard : public Sapphire::ScriptAPI::InstanceContentScript
{
public:
  TheNavelHard() : Sapphire::ScriptAPI::InstanceContentScript( 20005 )
  { }

  void onInit( InstanceContent& instance ) override
  {
    Entity::EventObjectPtr pEObj;

    pEObj = instance.addEObj( "Entrance", 2000182, 4236868, 4236873, 5, { 0.000000f, 0.000000f, 24.000000f }, 1.000000f, 0.000000f, 0 ); 
    // States -> vf_lock_on (id: 11) vf_lock_of (id: 12) 
    pEObj->addCollisionBox( { 0.000000, 2.000000, 21.000000 }, -0.000000, 1.300000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { 0.009802, 2.000000, 27.000000 }, -0.000000, 1.300000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { 3.000000, 2.000000, 24.003891 }, -1.570451, 1.300000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { -3.000000, 2.000000, 24.010977 }, -1.570451, 1.300000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { -2.100000, 2.000000, 21.900000 }, -0.785398, 1.400000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { 2.100000, 2.000000, 26.100000 }, -0.785398, 1.400000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { 2.100000, 2.000000, 21.900000 }, 0.785398, 1.400000, 4.000000, 0.250000 );
    pEObj->addCollisionBox( { -2.100000, 2.000000, 26.100000 }, 0.785398, 1.400000, 4.000000, 0.250000 );

    pEObj = instance.addEObj( "Exit", 2000139, 0, 4236883, 4, { 0.000000f, 0.000000f, -10.000000f }, 1.000000f, 0.000000f, 0 );

    instance.getDungeon().load( "theNavelHard" );
  }

  void onTalk( InstanceContent& instance, Entity::Player& player, Entity::EventObject& eobj, uint32_t eventId ) override
  {
    instance.getDungeon().interact( player, eobj );
  }
};

EXPOSE_SCRIPT( TheNavelHard );