"""Regression fixtures for the 3.3 skill importer. Run with python -B."""
import io
import struct
import unittest

import mapEnemySkills as mapper


class EnemySkillTests(unittest.TestCase):
    def test_dungeon_behaviors(self):
        _, _, groups, _ = mapper.inventory()
        catalogue = mapper.read(mapper.DATA / "enemySkills.json")
        actions = {int(i): a["name"] for path in (mapper.DATA / "actions").glob("*.json")
                   for i, a in mapper.read(path).items()}
        ambient = mapper.ambient()
        enabled, _ = mapper.validate(catalogue, groups, ambient, actions)
        special = mapper.dungeon_behaviors(catalogue, groups, enabled, ambient, actions)
        self.assertEqual(special[157, 344, 982], ("auto-attack", 872))
        self.assertEqual(special[172, 1535, 1473], ("auto-attack", 1041))
        self.assertEqual(special[169, 437, 261], ("hazard", 730))
        self.assertEqual(special[170, 1806, 1628], ("hazard", 953))
        for base, action in [(1493, 720), (1494, 475), (1495, 722)]:
            self.assertEqual(enabled[167, 1681, base], {action})
        gaps = [k for k in groups if k[0] in mapper.DUTIES and k[:2] not in ambient
                and k not in special and k not in enabled]
        self.assertEqual(gaps, [])
        catalogue["hazards"].append(catalogue["hazards"][0])
        with self.assertRaises(ValueError):
            mapper.dungeon_behaviors(catalogue, groups, enabled, ambient, actions)

    def test_packet_lifetimes_and_timestamps(self):
        def packet(op, unix, fields, size=64, direction="S"):
            buf = bytearray(size)
            struct.pack_into("<I", buf, 4, 0x40000001)
            struct.pack_into("<H", buf, 18, op)
            for offset, value in fields:
                struct.pack_into("<I", buf, 32 + offset, value)
            return (f"<PacketEntry><Direction>{direction}</Direction><Message>{op:04X}</Message>"
                    f"<SystemMsTime>10</SystemMsTime><PacketUnixTime>{unix}</PacketUnixTime>"
                    f"<Data>{buf.hex()}</Data></PacketEntry>")

        zone = packet(0x19A, 100, [(0, 148 << 16)])
        mob = packet(0x190, 101, [(0, 42), (4, 56), (8, 59), (104, 5 << 16),
                                  (108, 500), (116, 500)], 680)
        start = packet(0x196, 102, [(0, 971), (12, 125)])
        again = packet(0x196, 105, [(0, 971), (12, 125)])
        hit = packet(0x147, 103, [(8, 971), (20, 314)])
        health = packet(0x140, 104, [(4, 200), (8, 500)])
        cancel = packet(0x142, 106, [(0, 15), (12, 971)])
        remove = packet(0x191, 107, [(4, 0x40000001)])
        client = packet(0x196, 108, [(0, 971)], direction="C")
        xml = ("<Capture>" + zone + mob + client + start + hit + health + again + cancel +
               remove + hit + mob + zone + hit + "</Capture>")
        events = list(mapper.packet_events(io.StringIO(xml), {(148, 42): (148, 56, 59)}))
        self.assertEqual([e[2] for e in events], ["start", "result", "start", "interrupt"])
        self.assertEqual(events[0][3][2], "102")
        self.assertEqual(events[2][3][2], "105")
        self.assertEqual(events[2][-1], (200, 500))
        self.assertEqual(list(mapper.packet_events(io.StringIO(xml), {(148, 42): (148, 56, 99)})), [])

    def test_act_aoe_and_despawn(self):
        class Log:
            def open(self, **kwargs):
                lines = ["01|start|94|Central Shroud", "03|spawn|4001|Sprite|00|05|0|0||56|59",
                         "20|cast|4001|Sprite|3CB|Water|125"]
                for index in ("0", "1"):
                    lines.append("|".join(["22", "hit", "4001", "Sprite", "3CB", "Water", "125"] +
                                          [""] * 34 + ["1234", index, "2"]))
                lines += ["04|remove|4001", "21|stale|4001|Sprite|3CB|Water|125"]
                return io.StringIO("\n".join(lines))
        events = list(mapper.act_events(Log(), {(148, 56, 59): []}))
        self.assertEqual([(e[1], e[2]) for e in events], [(971, "start"), (971, "result")])

    def test_collect_uses_local_ids_and_exact_duty(self):
        payload = {"results": [{"id": 9999, "name": "Loop", "sources": [
            {"text": "Painted Colibri - Brayflox's Longstop (Hard)"},
            {"text": "Painted Colibri - Brayflox's Longstop"}]}]}
        key = (158, 1289, 1043)
        args = (payload, {1289: "painted colibri"}, {158: ("s1d2", "Brayflox's Longstop")})
        self.assertEqual(list(mapper.collect_leads(*args, {key: []}, {"loop": [923]})), [(key, 923)])
        ambiguous = {key: [], (158, 1289, 99): []}
        self.assertEqual(list(mapper.collect_leads(*args, ambiguous, {"loop": [923]})), [])

    def test_ambient_conflicts_and_auto_attacks(self):
        profile = {"territory": 148, "nameId": 56, "baseId": 59, "minLevel": 5,
                   "maxLevel": 9, "skills": [{"actionId": 971, "range": 25, "initialDelayMs": 1500, "cooldownMs": 7000}]}
        table = {"effects": {"971": {"name": "Water"}}, "profiles": [profile]}
        groups = {(148, 56, 59): [(42, 5)]}
        with self.assertRaises(ValueError):
            mapper.validate(table, groups, {(148, 56): {971}}, {971: "Water"})
        with self.assertRaises(ValueError):
            mapper.validate(table, groups, {}, {971: "attack"})
        skill = profile["skills"][0]
        for minimum in (-1, 2.5, 25, 26):
            skill["minRange"] = minimum
            with self.assertRaises(ValueError):
                mapper.validate(table, groups, {}, {971: "Water"})
        skill["minRange"] = 5
        mapper.validate(table, groups, {}, {971: "Water"})
        table["profiles"].append(profile)
        with self.assertRaises(ValueError):
            mapper.validate(table, groups, {}, {971: "Water"})


if __name__ == "__main__":
    unittest.main()
