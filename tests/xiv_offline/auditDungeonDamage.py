"""Audit dungeon damage profiles against shipped layouts and encounter timelines."""
import json
import re
from collections import defaultdict
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
DATA = ROOT / "data"
WORLD = ROOT / "src/world"
DUTIES = {
    150: ("theKeeperoftheLake", "l1d1"),
    157: ("sastasha", "s1d1"),
    158: ("brayflox", "s1d2"),
    159: ("theWanderersPalace", "s1d3"),
    160: ("pharosSirius", "s1d4"),
    161: ("copperbell", "w1d1"),
    163: ("theSunkenTempleofQarn", "w1d3"),
    164: ("tamtara", "f1d1"),
    166: ("haukke", "f1d2"),
    167: ("amdaporKeep", "f1d3"),
    168: ("stoneVigil", "r1d1"),
    169: ("totorak", "f1r1"),
    170: ("cuttersCry", "w1r1"),
    171: ("dzemaelDarkhold", "r1r1"),
    172: ("theAurumVale", "r1r2"),
    188: ("theWanderersPalaceHard", "s1d8"),
    189: ("amdaporKeepHard", "f1d7"),
    217: ("castrumMeridianum", "w1d4"),
    224: ("thePraetorium", "w1d5"),
    349: ("copperbellMinesHard", "w1d6"),
    350: ("haukkeManorHard", "f1d4"),
    360: ("halataliHard", "w1d7"),
    361: ("hullbreakerIsle", "s1d5"),
    362: ("brayfloxsLongstopHard", "s1d6"),
    363: ("theLostCityofAmdapor", "f1d5"),
    365: ("theStoneVigilHard", "r1d2"),
    367: ("theSunkenTempleofQarnHard", "w1d8"),
    371: ("snowcloak", "r1d3"),
    373: ("theTamTaraDeepcroftHard", "f1d6"),
    387: ("sastashaHard", "s1d7"),
    416: ("theGreatGubalLibrary", "d2d3"),
    421: ("theVault", "r2d2"),
    435: ("theAery", "d2d2"),
    438: ("theAetherochemicalResearchFacility", "a2d1"),
    441: ("sohmAl", "d2d1"),
}

# These actions are dispatched by C++ outside the configured rotations.
SCRIPTED = {
    1334: {531}, 2419: {1720, 1721, 1722}, 2701: {1899}, 2761: {2105},
    2994: {2235}, 2998: {2293, 2294, 2295}, 3000: {2299, 2302, 2336},
    3007: set(range(2310, 2315)), 3008: set(range(2310, 2315)),
    3050: {2390, 2391}, 3053: {2320, 2325, 2350}, 3258: {3054}, 3259: {3062, 3064},
    3264: {3070}, 3284: {2897, 2898, 2899}, 3335: {3084}, 3338: {3087, 3088, 3089},
    3342: {3100, 3103}, 3348: {3107}, 3349: {3108, 3109, 3110},
    3734: {3811, 3812, 3813, 3816, 3817, 3818, 3819},
}


def load(path):
    return json.loads(path.read_bytes())


def audit():
    actions = {int(i): row for file in (DATA / "actions").glob("*.json")
               for i, row in load(file).items()}
    text = (WORLD / "Action/DungeonBossDamageData.h").read_text(encoding="utf-8")
    rows = [tuple(map(int, row.split(","))) for row in
            re.findall(r"^    \{ ([0-9, ]+) \},", text, re.MULTILINE)]
    keys = [row[:5] for row in rows]
    assert keys and keys == sorted(set(keys))
    assert {row[0] for row in rows} == DUTIES.keys() - {164}
    covered = {row[:4] for row in rows}
    fights = swings = abilities = 0
    for zone, (name, code) in DUTIES.items():
        layouts = {int(i): obj["baseInfo"] for group in load(DATA / "bnpcs" / code / (code + ".json")).values()
                   for i, obj in group.get("bnpcs", {}).items()}
        identity = {i: (zone, row["baseId"], row["nameId"], row["level"]) for i, row in layouts.items()}
        ranks = {identity[i]: row["bnpcRankId"] for i, row in layouts.items()}
        rules = defaultdict(set)
        profiles = defaultdict(set)
        for file in (DATA / "encounterTimelines/dungeons" / name).glob("*.json"):
            encounter = load(file)
            actors = {identity[a["layoutId"]] for a in encounter.get("actors", [])
                      if a.get("layoutId") in identity}
            # Crystal Veil and the original Tam-Tara use a custom path in Action.cpp.
            if encounter.get("lockout", {}).get("enabled") and actors:
                fights += 1
                assert actors & covered or zone == 164 or (zone == 171 and file.stem == "AllSeeingEye"), file
            for key in actors:
                _, base, npc, level = key
                for c in encounter.get("combatProfiles", []):
                    if c.get("nameId") == npc and c.get("baseId", base) == base:
                        profiles[key].add((c.get("autoAttackId"), c.get("autoAttackPotency", 0)))
                for rule in encounter.get("actions", []):
                    if rule.get("nameId") != npc or rule.get("baseId", base) != base:
                        continue
                    for action in rule.get("rotation", []) or [rule.get("actionId")]:
                        rules[key, action].add(actions.get(action, {}).get("potency") or rule.get("fallbackPotency", 0))
        for row in rows:
            if row[0] != zone:
                continue
            key = row[:4]
            action, original, potency = row[4:7]
            assert key in ranks and 0 < potency < 10000, row
            if action:
                abilities += 1
                assert len(row) == 7 and original > 1, row
                assert action not in {502, 503, 947, 951, 1114, 1193, 3104, 3105, 3106}, row
                assert original in rules[key, action] or action in SCRIPTED.get(key[1], set()), row
            else:
                swings += 1
                swing, rank = row[7:]
                assert original == 0 and rank == ranks[key], row
                assert not profiles[key] or profiles[key] == {(swing, 0)}, (row, profiles[key])
                assert actions[swing]["potency"] == 110 or swing in (878, 1882), row
        if zone == 363:
            assert rules[(363, 2684, 2564, 50), 1884] == {660}
        if zone == 350:
            assert profiles[(350, 2415, 2341, 50)] == {(1700, 280)}
    print(f"{len(DUTIES)} dungeons, {fights} lockouts, {swings} basic attacks, {abilities} named attacks")


if __name__ == "__main__":
    audit()
