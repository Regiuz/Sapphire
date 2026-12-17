#include "LancerTraining.h"

// My First Spear
class ClsLnc100 : public Sapphire::ScriptAPI::LancerTraining
{
public:
  ClsLnc100() : LancerTraining( 65754, Route::AdditionalClass )
  {
  }
};

EXPOSE_SCRIPT( ClsLnc100 );
