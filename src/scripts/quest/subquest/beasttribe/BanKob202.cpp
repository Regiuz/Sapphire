#include "FateDelivery.h"

using namespace Sapphire;

// The Lode Warrior
class BanKob202 : public ScriptAPI::FateDelivery
{
public:
  BanKob202() : FateDelivery( 66872, 1005929 ) {}
};

EXPOSE_SCRIPT( BanKob202 );
