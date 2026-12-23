#include "NavelTrial.h"

class TheNavelHard : public Sapphire::NavelTrial
{
public:
  TheNavelHard() : NavelTrial( 20005, "theNavelHard" )
  { }
};

EXPOSE_SCRIPT( TheNavelHard );
