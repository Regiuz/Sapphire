#include "LancerTraining.h"

// Way of the Lancer
class ClsLnc000 : public Sapphire::ScriptAPI::LancerTraining
{
public:
  ClsLnc000() : LancerTraining( 65559, Route::StartingClass )
  {
  }
};

EXPOSE_SCRIPT( ClsLnc000 );
