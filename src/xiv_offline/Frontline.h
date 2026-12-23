#pragma once

#include <cstdint>

namespace Sapphire::World::Frontline
{
  // Offline Secure substitutes a timed capture course for the two opposing alliances.
  struct Match
  {
    uint32_t playerId = 0;
    bool done = false;
    int rank = 0, captures = 0, lastPoint = -1, prevPoint = -1;
    uint64_t startMs = 0, lastMs = 0;
    int32_t holdMs = 0, score = 0, simA = 0, simB = 0;

    static constexpr int MARKS[4] = { 0, 600, 450, 300 };
    static constexpr float RADIUS = 25.0f, VERT = 12.0f;
    static constexpr int32_t HOLD_MS = 4000, DURATION_MS = 240000, GAP_MS = 2000;
    struct P { float x, y, z; };
    // 0-2: north triangle (radius 10, actual north objective coords)
    // The other three points are east, west and center.
    static constexpr P PTS[6] = {
      { 0.f, -15.f, -163.f }, { 19.f, -15.f, -200.f }, { -19.f, -15.f, -200.f },
      { 148.f, -15.f, 86.f }, { -151.f, -15.f, 86.f }, { 0.f, 30.f, 1.f }
    };
    static constexpr float RADII[6] = { 10.f, 10.f, 10.f, RADIUS, RADIUS, RADIUS };
    static constexpr const char* NAMES[6] = { "North A", "North B", "North C", "East", "West", "Center" };
    static constexpr unsigned marks( int place ) { return place >= 1 && place <= 3 ? MARKS[place] : 0; }

    void update(uint64_t nowMs, float x, float y, float z) {
      if (done)
        return;

      int point = -1;
      for (int i = 0; i < 6; ++i) {
        const float dx = x - PTS[i].x;
        const float dz = z - PTS[i].z;
        if (dx * dx + dz * dz <= RADII[i] * RADII[i] &&
            (y - PTS[i].y) * (y - PTS[i].y) <= VERT * VERT) {
          point = i;
          break;
        }
      }

      if (startMs == 0) {
        startMs = nowMs;
        lastMs = nowMs;
        prevPoint = point;
        return;
      }

      if (nowMs <= lastMs)
        return;
      const uint64_t dt = nowMs - lastMs;
      lastMs = nowMs;
      const auto elapsedMs = nowMs - startMs;

      if (elapsedMs >= DURATION_MS) {
        done = true;
        simA = 340;
        simB = 250;
        if (captures >= 2) {
          score = captures * 100;
          rank = 1 + (score < simA) + (score < simB);
        }
        else {
          score = 0;
          rank = 0;
        }
        return;
      }

      if (point < 0 || point != prevPoint || point == lastPoint || dt > GAP_MS) {
        holdMs = 0;
        prevPoint = point;
        return;
      }
      holdMs += static_cast< int32_t >( dt );
      if (holdMs >= HOLD_MS) {
        ++captures;
        lastPoint = point;
        holdMs = 0;
      }
    }
  };
}
