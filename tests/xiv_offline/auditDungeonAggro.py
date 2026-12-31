"""Measure first combat contacts in a local 3.3 XML export without emitting player data."""
import argparse
from collections import Counter
import json
import math
from pathlib import Path
import struct
import xml.etree.ElementTree as ET


def u32(data, offset=0):
    return struct.unpack_from("<I", data, offset)[0]


def packets(path):
    for _, entry in ET.iterparse(path):
        if entry.tag != "PacketEntry":
            continue
        data = bytes.fromhex(entry.findtext("Data") or "")
        side = entry.findtext("Direction")
        tick = int(entry.findtext("PacketUnixTime"))
        entry.clear()
        if len(data) >= 32 and data[12:14] == b"\x03\x00":
            yield tick, side, struct.unpack_from("<H", data, 18)[0], u32(data, 4), data[32:]


def audit(path, layouts):
    stream = list(packets(path))
    positions, spawns, previous = {}, {}, {}
    players, engaged, targeted = set(), set(), set()
    calls = {u32(b, 4) for _, side, op, _, b in stream
             if side == "S" and op == 0x143 and len(b) >= 8 and b[:2] == b"\x0b\x00"}
    moves, speeds = Counter(), Counter()
    print("layout sense range group role prior_action distance prior_distance target_age_s")
    for index, (tick, side, op, actor, body) in enumerate(stream):
        if side == "C":
            if op == 0x278 and len(body) == 40:
                moves[body[12], body[13]] += 1
                positions[actor] = struct.unpack_from("<3f", body, 16), tick
                players.add(actor)
            continue
        if side != "S":
            continue
        if op == 0x190 and len(body) >= 632:
            if body[50] == 1:
                players.add(actor)
            elif body[50] == 2:
                spawns[actor] = u32(body)
            positions[actor] = struct.unpack_from("<3f", body, 620), tick
        elif op == 0x192 and len(body) >= 12:
            if actor in players and body[3] == 0x40:
                speeds[body[2], body[4]] += 1
            if actor in positions:
                previous[actor] = positions[actor][0]
            xyz = struct.unpack_from("<3H", body, 6)
            positions[actor] = tuple(x / 32.7675 - 1000 for x in xyz), tick
        elif actor in players:
            # RequestCast and both ActionResult formats. Treat any prior
            # player targeting as a confounder, even without confirmed damage.
            if op == 0x196 and len(body) >= 16:
                targeted.add(u32(body, 12))
            elif op in (0x146, 0x147) and len(body) >= 36:
                targeted.add(u32(body))
                if op == 0x146:
                    targeted.add(u32(body, 32))
                elif len(body) >= 1192:
                    targeted.update(u32(body, 1064 + 8*i) for i in range(min(body[31], 16)))
        elif (op == 0x142 and len(body) >= 8 and body[:2] == b"\x04\x00" and u32(body, 4) == 1
              and actor not in engaged and spawns.get(actor) in layouts):
            engaged.add(actor)
            # Pair first SetBattle with the same NPC's nearby SetTarget.
            target = next((u32(b, 24) for _, s, k, a, b in stream[index + 1:index + 28]
                           if s == "S" and k == 0x144 and a == actor and len(b) >= 28
                           and b[:2] == b"\x32\x00"), None)
            if target not in players or target not in positions:
                continue
            layout = spawns[actor]
            npc = layouts[layout]
            group = npc["linkData"]["linkGroup"]
            sense = npc["SenseInfo"]
            role = "caller" if actor in calls else ("grouped" if group else "solo")
            point, time = positions[target]
            pos = positions[actor][0]
            prior = f"{math.dist(previous[actor], point):.1f}" if actor in previous else "-"
            print(layout, sense["Sense"][0], sense["SenseRange"][0], group, role,
                  "yes" if actor in targeted else "no", f"{math.dist(pos, point):.1f}", prior, tick - time)
    print("Instance movements", sum(moves.values()), "with 0x40", sum(n for (f, _), n in moves.items() if f & 64))
    print("Flags", " ".join(f"{f:02x}/{s:02x}={n}" for (f, s), n in moves.most_common()))
    print("Player animation/speed with state 40",
          " ".join(f"{f:02x}/{s}={n}" for (f, s), n in speeds.most_common()))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("xml", type=Path)
    parser.add_argument("--zone", default="f1d1", help="BNpc zone code, default Tam-Tara")
    args = parser.parse_args()
    file = Path(__file__).resolve().parents[2] / "data" / "bnpcs" / args.zone / (args.zone + ".json")
    groups = json.loads(file.read_text(encoding="utf-8-sig"))
    audit(args.xml, {int(k): npc for group in groups.values() for k, npc in group["bnpcs"].items()})
