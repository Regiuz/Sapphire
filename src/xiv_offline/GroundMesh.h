#pragma once

#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <vector>

#include <recastnavigation/Detour/Include/DetourCommon.h>

namespace Sapphire::Common::Navi
{
  // Keep the original walkable collision faces and Recast's XZ partition tree.
  // Tile cache polygons alone lose height detail on stairs and uneven terrain.
  class GroundMesh
  {
  public:
    struct Node {
      float min[ 2 ];
      float max[ 2 ];
      uint32_t next;
      uint32_t first;
      uint32_t count;
    };

    struct Triangle {
      float vertices[ 3 ][ 3 ];
    };

    static bool save( const std::filesystem::path& path, const std::vector< Node >& nodes,
                      const std::vector< Triangle >& triangles )
    {
      if( nodes.empty() || triangles.empty() )
        return false;
      std::ofstream out( path, std::ios::binary );
      Header header{ MAGIC, static_cast< uint32_t >( nodes.size() ), static_cast< uint32_t >( triangles.size() ) };
      out.write( reinterpret_cast< const char* >( &header ), sizeof( header ) );
      out.write( reinterpret_cast< const char* >( nodes.data() ), nodes.size() * sizeof( Node ) );
      out.write( reinterpret_cast< const char* >( triangles.data() ), triangles.size() * sizeof( Triangle ) );
      out.close();
      return out.good();
    }

    bool load( const std::filesystem::path& path )
    {
      std::ifstream in( path, std::ios::binary | std::ios::ate );
      const auto size = in.tellg();
      Header header{};
      in.seekg( 0 );
      in.read( reinterpret_cast< char* >( &header ), sizeof( header ) );
      if( !in || header.magic != MAGIC || !header.nodes || !header.triangles ||
          header.nodes > 1000000 || header.triangles > 8000000 ||
          size != static_cast< std::streamoff >( sizeof( header ) + header.nodes * sizeof( Node ) +
                                                 header.triangles * sizeof( Triangle ) ) )
        return false;
      std::vector< Node > nodes( header.nodes );
      std::vector< Triangle > triangles( header.triangles );
      in.read( reinterpret_cast< char* >( nodes.data() ), nodes.size() * sizeof( Node ) );
      in.read( reinterpret_cast< char* >( triangles.data() ), triangles.size() * sizeof( Triangle ) );
      if( !in )
        return false;
      for( size_t i = 0; i < nodes.size(); ++i )
      {
        const auto& node = nodes[ i ];
        if( node.next <= i || node.next > nodes.size() || node.first > triangles.size() ||
            node.count > triangles.size() - node.first )
          return false;
      }
      m_nodes.swap( nodes );
      m_triangles.swap( triangles );
      return true;
    }

    bool empty() const { return m_nodes.empty(); }

    bool getHeight( float x, float y, float z, float& height ) const
    {
      const float point[]{ x, y, z };
      // Stay on the agent's floor. Never drop to the terrain under a bridge.
      float nearest = 1.25f;
      bool found = false;
      for( size_t i = 0; i < m_nodes.size(); )
      {
        const auto& node = m_nodes[ i ];
        if( x < node.min[ 0 ] || x > node.max[ 0 ] || z < node.min[ 1 ] || z > node.max[ 1 ] )
        {
          i = node.next;
          continue;
        }
        ++i;
        for( auto j = node.first; j < node.first + node.count; ++j )
        {
          const auto& v = m_triangles[ j ].vertices;
          float h = 0.f;
          if( dtClosestHeightPointTriangle( point, v[ 0 ], v[ 1 ], v[ 2 ], h ) && std::abs( h - y ) < nearest )
          {
            nearest = std::abs( h - y );
            height = h;
            found = true;
          }
        }
      }
      return found;
    }

  private:
    static constexpr uint32_t MAGIC = 0x47524431;
    struct Header {
      uint32_t magic;
      uint32_t nodes;
      uint32_t triangles;
    };

    std::vector< Node > m_nodes;
    std::vector< Triangle > m_triangles;
  };
}// namespace Sapphire::Common::Navi
