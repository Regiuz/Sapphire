#include "../CompanyRecruitment.h"

class ManFst302 : public Sapphire::ScriptAPI::CompanyRecruitment
{
public:
  ManFst302() : CompanyRecruitment( 66216, 1004884, 1002394, 1004886, 46, 19 )
  {
  }
};

EXPOSE_SCRIPT( ManFst302 );
