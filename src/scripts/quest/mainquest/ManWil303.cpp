#include "CompanyOath.h"

class ManWil303 : public Sapphire::ScriptAPI::CompanyOath
{
public:
  ManWil303() : CompanyOath( 66221, 1002391, 3 )
  {
  }
};

EXPOSE_SCRIPT( ManWil303 );
