#include "TestSuites.h"

#include <fstream>
#include <map>
#include <set>
#include <Service.h>
#include <Exd/ExdData.h>
#include <Logging/Logger.h>
#include <Script/NativeScriptMgr.h>
#include <Script/ScriptMgr.h>
#include <algorithm>

using namespace Sapphire;
using namespace Sapphire::World;

namespace
{
  std::map< uint32_t, std::set< Tests::Coverage > > checks;
}

void Tests::recordCoverage( uint32_t questId, Coverage check )
{
  checks[ questId ].insert( check );
}

bool Tests::auditQuests()
{
  auto& exd = Common::Service< Data::ExdData >::ref();
  auto& scripts = Common::Service< Scripting::ScriptMgr >::ref().getNativeScriptHandler();
  auto ids = exd.getIdList< Excel::Quest >();
  std::sort( ids.begin(), ids.end() );
  std::ofstream out( "log/quest-coverage.tsv" );
  out << "quest\tname\tlevel\tscript\tloaded\tinteraction\ttimeline\tcombat\tmissing_prerequisite_scripts\n";
  const auto loaded = [ & ]( uint32_t id ) {
    return static_cast< bool >( scripts.getScript< ScriptAPI::QuestScript >( id ) );
  };
  size_t total = 0;
  size_t count = 0;
  size_t simulated = 0;
  for( const auto id : ids )
  {
    auto pQuest = exd.getRow< Excel::Quest >( id );
    if( !pQuest )
      continue;
    const auto& data = pQuest->data();
    const auto name = pQuest->getString( data.Text.Name );
    const auto script = pQuest->getString( data.Script );
    if( name.empty() || script.empty() )
      continue;

    const bool registered = loaded( id );
    const auto& covered = checks[ id ];
    out << id << '\t' << name << '\t' << +data.ClassLevel << '\t' << script << '\t' << registered << '\t'
        << covered.count( Coverage::Interaction ) << '\t' << covered.count( Coverage::Timeline ) << '\t'
        << covered.count( Coverage::Combat ) << '\t';
    for( const auto previous : data.PrevQuest )
      if( previous && !loaded( previous ) )
        out << previous << ' ';
    out << '\n';
    simulated += covered.count( Coverage::Combat );
    ++total;
    if( registered )
      ++count;
  }
  Logger::info( "Quest audit: {}/{} named client quests have loaded scripts", count, total );
  return out.good() && count && simulated;
}
