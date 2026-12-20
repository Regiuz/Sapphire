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

    // Two-sided ray against collision faces. Skip endpoints so standing against
    // a wall or targeting an object on it does not count as crossing that wall.
    bool intersectsSegment( const float* a, const float* b ) const
    {
      float d[ 3 ];
      dtVsub( d, b, a );
      for( size_t i = 0; i < m_nodes.size(); )
      {
        const auto& node = m_nodes[ i ];
        float lo = 0.001f, hi = 0.999f;
        for( int k = 0; k < 2; ++k )
        {
          const int axis = k * 2;
          if( std::abs( d[ axis ] ) < 1e-6f )
          {
            if( a[ axis ] < node.min[ k ] || a[ axis ] > node.max[ k ] )
              hi = -1.f;
            continue;
          }
          float u = ( node.min[ k ] - a[ axis ] ) / d[ axis ];
          float v = ( node.max[ k ] - a[ axis ] ) / d[ axis ];
          lo = dtMax( lo, dtMin( u, v ) );
          hi = dtMin( hi, dtMax( u, v ) );
        }
        if( lo > hi )
        {
          i = node.next;
          continue;
        }
        ++i;
        for( auto j = node.first; j < node.first + node.count; ++j )
        {
          const auto& v = m_triangles[ j ].vertices;
          float e1[ 3 ], e2[ 3 ], p[ 3 ], q[ 3 ], offset[ 3 ];
          dtVsub( e1, v[ 1 ], v[ 0 ] );
          dtVsub( e2, v[ 2 ], v[ 0 ] );
          dtVcross( p, d, e2 );
          const float det = dtVdot( e1, p );
          if( std::abs( det ) < 1e-7f )
            continue;
          dtVsub( offset, a, v[ 0 ] );
          const float u = dtVdot( offset, p ) / det;
          if( u < 0.f || u > 1.f )
            continue;
          dtVcross( q, offset, e1 );
          const float w = dtVdot( d, q ) / det;
          const float t = dtVdot( e2, q ) / det;
          if( w >= 0.f && u + w <= 1.f && t > 0.001f && t < 0.999f )
            return true;
        }
      }
      return false;
    }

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
