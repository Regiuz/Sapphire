#include "FateDelivery.h"

using namespace Sapphire;

// Clutchfather Knows Best
class BanSah207 : public ScriptAPI::FateDelivery
{
public:
  BanSah207() : FateDelivery( 66932, 1005939 ) {}
};

EXPOSE_SCRIPT( BanSah207 );
