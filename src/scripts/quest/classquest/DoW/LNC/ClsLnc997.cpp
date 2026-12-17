#include "CourageOfStone.h"

using namespace Sapphire;

// Courage of Stone
class ClsLnc997 : public ScriptAPI::CourageOfStone
{
public:
  ClsLnc997() : CourageOfStone( 65679, { 3895753, 2000967, { 3785539, 3785540 } },
                                  { 3895754, 2000918, { 3785703, 3785704 } } )
  {
  }
};

EXPOSE_SCRIPT( ClsLnc997 );
