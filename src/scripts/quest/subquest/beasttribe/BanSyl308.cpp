#include "FateDelivery.h"

using namespace Sapphire;

// Boar Wars
class BanSyl308 : public ScriptAPI::FateDelivery
{
public:
  BanSyl308() : FateDelivery( 66820, 1005563 ) {}
};

EXPOSE_SCRIPT( BanSyl308 );
