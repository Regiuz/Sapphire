#include "../FieldItemQuest.h"

using namespace Sapphire;

// A Leg Up
class GaiUsa903 : public ScriptAPI::FieldItemQuest
{
public:
  GaiUsa903() : FieldItemQuest( 66334, 1006258, { { 2001996 }, { 2001997 }, { 2001998 } } )
  {
  }
};

EXPOSE_SCRIPT( GaiUsa903 );
