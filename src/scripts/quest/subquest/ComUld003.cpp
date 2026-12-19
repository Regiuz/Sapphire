#include "HuntIntroduction.h"

class ComUld003 : public Sapphire::ScriptAPI::HuntIntroduction
{
public:
  ComUld003() : HuntIntroduction( 67101, 1001634, 1001379 ) {}
};

EXPOSE_SCRIPT( ComUld003 );
