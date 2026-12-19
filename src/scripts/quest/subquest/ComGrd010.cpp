#include "CompanyDuty.h"

class ComGrd010 : public Sapphire::ScriptAPI::CompanyDuty
{
public:
  ComGrd010() : CompanyDuty( 66665, 1000168, 1006516 ) {}
};

EXPOSE_SCRIPT( ComGrd010 );
