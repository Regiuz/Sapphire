#include "CourageOfStone.h"

using namespace Sapphire;

// Courage of Stone
class ClsLnc002 : public ScriptAPI::CourageOfStone
{
public:
  ClsLnc002() : CourageOfStone( 65571, { 3785532, 2000966, { 3785539, 3785540 } },
                                  { 3785665, 2000917, { 3785703, 3785704 } } )
  {
  }
};

EXPOSE_SCRIPT( ClsLnc002 );
