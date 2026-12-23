#include "NavelTrial.h"

class TheNavel : public Sapphire::NavelTrial
{
public:
  TheNavel() : NavelTrial( 20002, "navel" )
  { }
};

EXPOSE_SCRIPT( TheNavel );
