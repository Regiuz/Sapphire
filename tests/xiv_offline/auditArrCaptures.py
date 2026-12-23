"""Summarize ARR evidence from 3.3 XML exports without printing player identities."""
import argparse
from collections import Counter
import hashlib
from pathlib import Path
import struct
import xml.etree.ElementTree as ET


def streams(folder):
    seen = set()
    for path in sorted(folder.glob("*.xml")):
        packets = []
        digest = hashlib.sha256()
        for _, entry in ET.iterparse(path):
            if entry.tag != "PacketEntry":
                continue
            data = bytes.fromhex(entry.findtext("Data") or "")
            direction = entry.findtext("Direction")
            entry.clear()
            if len(data) < 32 or data[12:14] != bytes((3, 0)):
                continue
            digest.update(data)
            opcode = struct.unpack_from("<H", data, 18)[0]
            packets.append((direction, opcode, data[32:]))
        if packets and digest.digest() not in seen:
            seen.add(digest.digest())
            yield path.name, packets


def inventory_tail(message, first, second, batch):
    """Match the zone-only HandIn and GearSet0 operations, ignoring padding."""
    if message != struct.pack("<4I", 0xFFFFFFFF, 3, 1000, 0):
        return False
    if len(first) != 48 or len(second) != 48 or len(batch) < 11:
        return False
    operation = struct.Struct("<IB3xIIh2xIIIIh2xII")
    context, _, actor, *_ = operation.unpack(first)
    return (operation.unpack(first) == (context, 1, actor, 2005, -1, 0, 0, 0xE0000000, 0xFFFFFFFF, -1, 0, 0)
            and operation.unpack(second) == (context, 19, actor, 1000, -1, 0, 0, actor, 1000, -1, 0, 0)
            and struct.unpack_from("<IIBBB", batch) == (context, context, 5, 0, 3))


def audit(name, packets, counts):
    director = 0
    exit_word = None
    controls = []
    previous_server = (None, None)
    last_quest = {}
    for index, (direction, opcode, body) in enumerate(packets):
        if direction == "C":
            if opcode == 0x1FB and body:
                # The Duty Ready dialog uses the same opcode for both buttons.
                choice = {0: "commence", 1: "withdraw"}.get(body[0], "other")
                counts[f"duty ready {choice}"] += 1
            if opcode == 0x191 and len(body) >= 20:
                command, *args = struct.unpack_from("<5I", body)
                if command == 0x328 and args[0] >> 16 == 0x8003:
                    if args[1] == 0x80000001 and args[2] == 0:
                        counts["manual duty exits"] += 1
                    if 0x80032711 <= args[0] <= 0x8003271E and not any(args[1:]):
                        counts["ARR guildhest director order zero"] += 1
                if command in (0xCB, 0x2BF):
                    label = "party teleport answer" if command == 0xCB else "journal config"
                    counts[label] += 1
                    reply = next(((op, data) for side, op, data in packets[index + 1:index + 17]
                                  if side == "S"), (None, b""))
                    op, data = reply
                    if command == 0xCB:
                        # Declining the replayed Ul'dah invitation twice produced 1.
                        # A missing transfer alone is inconclusive in a truncated stream.
                        if args == [1, 0, 0, 0]:
                            counts["party teleport declines"] += 1
                            print(name, label, args, "declined")
                            continue
                        accepted = (not any(args) and op == 0x143 and len(data) >= 20
                                    and struct.unpack_from("<H2xII", data) == (0xCF, 4, 4))
                        counts["party answers followed by mode 4" if accepted else "unresolved party answers"] += 1
                        print(name, label, args, "mode 4" if accepted else "no immediate mode 4")
                    else:
                        print(name, label, args, "last quest sequence", last_quest.get(args[1]),
                              "next server opcode", hex(op) if op is not None else "none")
                        if op == 0x1EE:
                            counts["journal commands followed by tracking"] += 1
            if opcode == 0x1C9 and len(body) >= 16:
                layout, _, quest, phrase = struct.unpack_from("<4I", body)
                if quest == 67192:
                    print(name, "Golems Begone layout", layout, "phrase", phrase)
                    counts["Golems Begone speech"] += 1
            continue
        if direction != "S":
            continue
        previous, previous_server = previous_server, (opcode, body)
        if opcode == 0x1E1 and len(body) >= 7:
            last_quest[struct.unpack_from("<H", body, 4)[0]] = body[6]
        if opcode == 0x19A and len(body) >= 4:
            if exit_word is not None:
                destination = struct.unpack_from("<H", body, 2)[0]
                counts["tagged exits" if exit_word else "zero exits"] += 1
                print(name, "last director", hex(director), "exit", hex(exit_word), "to", destination)
                if exit_word not in (0, 0x8000 | destination):
                    counts["unexpected exit destinations"] += 1
            director = 0
            exit_word = None
        elif opcode in (0x226, 0x321) and len(body) >= 4:
            director = struct.unpack_from("<I", body)[0]
            if director in (0x80030000 + 10007, 0x80030000 + 10008):
                counts["level 25 guildhest director packets"] += 1
        if opcode == 0x143 and len(body) >= 24:
            category, first, _, _, fourth, _ = struct.unpack_from("<H2x5I", body)
            if category == 0xCF and first == 12:
                exit_word = fourth
            if category == 0x169:
                controls = [category]
                message = previous[1] if previous[0] == 0x1B5 else None
                operations = []
                control_values = [first]
                continue
            if controls:
                controls.append((category, first) if category == 0x16F else category)
                if category in (0x54, 0x23D):
                    control_values.append(first)
        elif controls:
            controls.append(opcode)
            operations.append(body)
        if len(controls) == 14:
            expected = [0x169, 0x54, 0x23D] + [(0x16F, i) for i in range(8)] + [0x1B2, 0x1B2, 0x1B1]
            if controls == expected:
                counts["ordered zone inventory sequences"] += 1
                counts[f"zone controls 169/54/23D {tuple(control_values)}"] += 1
                if len(operations) == 3 and inventory_tail(message, *operations):
                    counts["matching HandIn and equipment batches"] += 1
                else:
                    print(name, "different inventory operation fields")
                    counts["different inventory operation fields"] += 1
            else:
                print(name, "different zone inventory sequence", controls)
                counts["different zone inventory sequences"] += 1
            controls = []


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path, help="directory of 3.3 XML captures")
    counts = Counter({"level 25 guildhest director packets": 0})
    for filename, stream in streams(parser.parse_args().folder):
        counts["distinct streams"] += 1
        audit(filename, stream, counts)
    if not counts["distinct streams"]:
        parser.error("no IPC streams in the supplied directory")
    for label, total in sorted(counts.items()):
        print(label, total)
