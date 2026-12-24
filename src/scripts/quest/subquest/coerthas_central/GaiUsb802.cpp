#include "quest/QuestRoute.h"

using namespace Sapphire;

// Following the Evidence
class GaiUsb802 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb802() : QuestRoute( 66447 )
  {
    step( 0, Trigger::Talk, 1006384, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006412, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006413, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1006414, { dialogue( 4 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 1006413, { dialogue( 19 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 1006414, { dialogue( 20 ) } ).withoutProgress();
    step( 4, Trigger::Talk, 1006413, { prompt( 27 ), dialogue( 28 ) } ).give( Counter::BH, 2 );
    step( 4, Trigger::Talk, 1006414, { dialogue( 33 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Talk, 1006384, { prompt( 40 ), rewards( 41 ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    // Older saves reached the porter with one rosary and Haurchefant with none.
    if( quest.getUI8BH() < 2 && ( ( quest.getSeq() == 4 && actorId == 1006413 ) ||
                                 ( quest.getSeq() == SeqFinish && actorId == 1006384 ) ) )
      quest.setUI8BH( 2 );

    if( quest.getSeq() == 3 )
    {
      switch( actorId )
      {
        case 2002139: return search( quest, player, 1, 10 );
        case 2002141: return search( quest, player, 2, 12 );
        case 2002140: return search( quest, player, 3, 14 );
      }
    }
    QuestRoute::onTalk( quest, player, actorId );
  }

private:
  // The client uses BitFlag16 for the parcels. Older partial saves used BitFlag8.
  static bool searched( World::Quest& quest, uint8_t index )
  {
    return quest.getBitFlag16( index ) || quest.getBitFlag8( index );
  }

  void search( World::Quest& quest, Entity::Player& player, uint8_t index, uint16_t scene )
  {
    if( searched( quest, index ) )
      return;

    eventMgr().playQuestScene( player, getId(), scene, HIDE_HOTBAR,
      [ this, index ]( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
      {
        if( result.errorCode != Common::EVENT_SCENE_SUCCESS || quest.getSeq() != 3 || searched( quest, index ) )
          return;

        quest.setBitFlag16( index, true );
        // All three parcels count toward the journal. Only the first and third contain a rosary.
        const bool first = searched( quest, 1 );
        const bool empty = searched( quest, 2 );
        const bool third = searched( quest, 3 );
        const uint8_t count = first + empty + third;
        eventMgr().sendEventNotice( player, getId(), 2, 2, count, 3 );
        if( count < 3 )
        {
          quest.setUI8AH( count );
          quest.setUI8BH( first );
          quest.setUI8AL( empty );
          quest.setUI8BL( third );
          quest.setUI8CH( first + third );
          return;
        }

        quest.setUI8A( 0 );
        quest.setUI8B( 0 );
        quest.setUI8C( 0 );
        quest.setUI8E( 0 );
        quest.setUI8F( 0 );
        quest.setUI8BH( 2 );
        quest.setSeq( 4 );
      } );
  }
};

EXPOSE_SCRIPT( GaiUsb802 );
