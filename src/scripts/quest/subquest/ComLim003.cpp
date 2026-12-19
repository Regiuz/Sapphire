#include "HuntIntroduction.h"

class ComLim003 : public Sapphire::ScriptAPI::HuntIntroduction
{
public:
  ComLim003() : HuntIntroduction( 67100, 1003550, 1009552 ) {}
};

EXPOSE_SCRIPT( ComLim003 );
