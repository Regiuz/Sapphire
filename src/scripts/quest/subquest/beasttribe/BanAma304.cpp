#include "FateDelivery.h"

using namespace Sapphire;

// Pulling Fangs
class BanAma304 : public ScriptAPI::FateDelivery
{
public:
  BanAma304() : FateDelivery( 66781, 1005552 ) {}
};

EXPOSE_SCRIPT( BanAma304 );
