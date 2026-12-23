#include "FateDelivery.h"

using namespace Sapphire;

// A Coblyn Catastrophe
class BanKob301 : public ScriptAPI::FateDelivery
{
public:
  BanKob301() : FateDelivery( 66900, 1005930 ) {}
};

EXPOSE_SCRIPT( BanKob301 );
