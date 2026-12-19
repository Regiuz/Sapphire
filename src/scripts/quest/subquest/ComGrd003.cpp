#include "HuntIntroduction.h"

class ComGrd003 : public Sapphire::ScriptAPI::HuntIntroduction
{
public:
  ComGrd003() : HuntIntroduction( 67099, 1009294, 1009152 ) {}
};

EXPOSE_SCRIPT( ComGrd003 );
