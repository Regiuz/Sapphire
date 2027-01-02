"""Check trial/raid potency data against the 3.3 layouts and timeline actions."""
from collections import Counter
import csv
import json
from pathlib import Path
import re

from auditExtremeTrials import audit_extremes
from auditRaidRoutes import audit_routes

ROOT = Path(__file__).resolve().parents[2]
DATA = ROOT / 'data'
DUTIES = {
    143: 'r1fd',
    174: 'l1r1',
    202: 'w1fa',
    206: 's1fa',
    207: 'f1fa',
    208: 'r1fa',
    241: 's1b1',
    242: 's1b2',
    243: 's1b3',
    244: 's1b4',
    245: 's1b5',
    281: 'o1fa',
    292: 'w1fa_2',
    293: 's1fa_2',
    294: 'r1fa_2',
    295: 'w1fa_3',
    296: 's1fa_3',
    297: 'r1fa_3',
    332: 'w1f1_battle',
    348: 'w1fb',
    355: 'f1b1',
    356: 'f1b2',
    357: 'f1b3',
    358: 'f1b4',
    359: 'o1fa_2',
    364: 'f1fa_2',
    366: 'r1fb',
    368: 'r1f1_battle',
    369: 'w1d2_battle',
    372: 'l1r2',
    374: 'f1fb',
    375: 'f1fb_2',
    377: 'r1fc',
    380: 'f1b1_2',
    381: 'f1b2_2',
    382: 'f1b3_2',
    383: 'f1b4_2',
    394: 'f1f3_battle',
    426: 'z1e9',
    432: 'd2fa',
    436: 'a2fa',
    437: 'a2fb',
}


# Original comparison set. Layouts created from these observations are
# tested through the route bindings, independently of the exact damage table.
REFERENCE_TERRITORIES = {142, 151, 193, 194, 195, 196, 378, 396, 442, 443, 444, 445, 446, 447, 448,
           449, 450, 451, 452, 508, 517, 520, 521, 522, 523, 524, 529, 530, 531, 532,
           556, 559, 566}


ROUTES = {
    20012: (364, 'f1fa_2'),
    20018: (359, 'o1fa_2'),
    20021: (366, 'r1fb'),
    20023: (375, 'f1fb_2'),
    20025: (378, 'r1fc_2'),
    20026: (142, 'w1d7_battle'),
    20030: (396, 'f1d3_battle'),
    20032: (446, 'd2fa_2'),
    20034: (447, 'a2fa_2'),
    20036: (448, 'a2fb_2'),
    20037: (517, 'a2fd'),
    20038: (524, 'a2fd_2'),
    20039: (559, 'r1fe'),
    20040: (566, 'r1fe_2'),
    30001: (174, 'l1r1'),
    30002: (241, 's1b1'),
    30003: (242, 's1b2'),
    30004: (243, 's1b3'),
    30005: (244, 's1b4'),
    30006: (245, 's1b5'),
    30007: (355, 'f1b1'),
    30008: (356, 'f1b2'),
    30009: (357, 'f1b3'),
    30010: (358, 'f1b4'),
    30011: (372, 'l1r2'),
    30012: (380, 'f1b1_2'),
    30013: (381, 'f1b2_2'),
    30014: (382, 'f1b3_2'),
    30015: (383, 'f1b4_2'),
    30016: (193, 'w1b1'),
    30017: (194, 'w1b2'),
    30018: (195, 'w1b3'),
    30019: (196, 'w1b4'),
    30020: (151, 'l1r3'),
    30021: (442, 'd2a1'),
    30022: (443, 'd2a2'),
    30023: (444, 'd2a3'),
    30024: (445, 'd2a4'),
    30025: (449, 'd2a1_2'),
    30026: (450, 'd2a2_2'),
    30027: (451, 'd2a3_2'),
    30028: (452, 'd2a4_2'),
    30029: (508, 'z2r1'),
    30030: (520, 'd2a5'),
    30031: (521, 'd2a6'),
    30032: (522, 'd2a7'),
    30033: (523, 'd2a8'),
    30034: (529, 'd2a5_2'),
    30035: (530, 'd2a6_2'),
    30036: (531, 'd2a7_2'),
    30037: (532, 'd2a8_2'),
    30038: (556, 'z2r2'),
}


def audit_references():
    with Path(__file__).with_name('TrialRaidReference.csv').open(encoding='utf-8', newline='') as f:
        refs = list(csv.DictReader(f))
    keys = [(int(r['territory']), int(r['nameId']), int(r['actionId'])) for r in refs]
    assert keys == sorted(set(keys))
    assert not REFERENCE_TERRITORIES.intersection(DUTIES) and len(REFERENCE_TERRITORIES | set(DUTIES)) == 75
    # The fights labelled Blaster in the sampled normal reports were A8.
    assert {k[0] for k in keys} == REFERENCE_TERRITORIES - {521}
    for (z, n, action), r in zip(keys, refs):
        assert n and action and r['status'] == 'unbound' and int(r['hits']) >= 2
        assert float(r['medianDamage']) > 0 and r['era'] in ('3.3', 'HW', 'later')
        if r['era'] == '3.3':
            assert '2016-06-07' <= r['exampleDate'] < '2016-09-27'
        assert re.fullmatch(r'https://www.fflogs.com/reports/[A-Za-z0-9]{16}#fight=\d+', r['exampleFight'])
        if z in (521, 530):
            assert n not in (4707, 4708)
    print(f'{len(refs)} historical comparisons across {len({k[0] for k in keys})} reference territories')
    return {key: row['era'] for key, row in zip(keys, refs)}


def audit():
    references = audit_references()
    audit_routes(DATA, ROUTES, references, REFERENCE_TERRITORIES)
    audit_extremes(DATA)
    assert REFERENCE_TERRITORIES == {z for z, _ in ROUTES.values()} - set(DUTIES)
    header = (ROOT / 'src/world/Action/TrialRaidDamageData.h').read_text(encoding='utf-8')
    rows = [tuple(map(int, row.split(','))) for row in
            re.findall(r'^    \{ ([0-9, ]+) \},', header, re.MULTILINE)]
    keys = [row[:-1] for row in rows]
    assert keys and keys == sorted(set(keys))
    layouts = {}
    for z, prefix in DUTIES.items():
        path = DATA / 'bnpcs' / prefix / (prefix + '.json')
        for group in json.loads(path.read_bytes()).values():
            for lid, layout in group.get('bnpcs', {}).items():
                b = layout['baseInfo']
                layouts[int(lid)] = z, b['baseId'], b['nameId'], b['level'], b['bnpcRankId']
    actors = set(layouts.values())
    actions = {int(i): a for f in (DATA / 'actions').glob('*.json')
               for i, a in json.loads(f.read_bytes()).items()}
    covered = {r[:5] for r in rows}
    assert set(DUTIES) == {r[0] for r in rows}
    # These effects are announcements, scripted variants, instant kills or enrage.
    reserved = {10, 20, 645, 653, 1362, 1385, 1477, 1516, 1628, 2276, 3155}
    restored = {r[:6] for r in rows if not r[6]}
    assert (245, 2021, 1482, 50, 2, 1240) in restored
    for row in rows:
        k, action, original, potency = row[:5], *row[5:]
        assert k in actors and action not in reserved and 0 < potency < 10000, row
        if original:
            assert row[:6] not in restored and 1 < original < 9000, row
        else:
            assert k[0] in {174, 241, 242, 244, 245, 355, 356, 357, 358, 359, 364, 366, 372, 375, 381}, row
            lut = actions.get(action, {})
            fields = ('potency', 'comboPotency', 'flankPotency', 'frontPotency', 'rearPotency',
                      'curePotency', 'restoreMPPercentage', 'restoreTP', 'drawIn', 'cleanse', 'interruptCast')
            assert not any(lut.get(k) for k in fields) and not any(lut.get('statuses', {}).values()), row
    active = set()
    fallbacks = Counter()
    route_dirs = {f'raid{cid}' for cid in ROUTES}
    for f in (DATA / 'encounterTimelines').glob('**/*.json'):
        if f.parent.name != 'trials' and f.parent.parent.name != 'dungeons':
            continue
        # Dungeon routes are checked step by step above. Their explicit fallback
        # potencies do not require a separate row in the original lookup.
        if f.parent.name in route_dirs:
            continue
        t = json.loads(f.read_bytes())
        members = {layouts[x['layoutId']] for x in t.get('actors', []) if x.get('layoutId') in layouts}
        if not members:
            continue
        active.update(k[0] for k in members)
        assert members & covered, f
        for rule in t.get('actions', []):
            for i in rule.get('rotation') or [rule.get('actionId', 0)]:
                action_potency = actions.get(i, {}).get('potency') or 0
                fallback = rule.get('fallbackPotency', 0)
                amount = action_potency or fallback
                if i in reserved or not i or not 1 < amount < 9000:
                    continue
                possible = [k for k in members if k[2] == rule['nameId'] and k[1] == rule.get('baseId', k[1])]
                if any(k + (i, amount) in keys for k in possible):
                    continue
                assert i in actions and not action_potency and fallback and possible, (f, i, amount, possible)
                for k in possible:
                    fallbacks[k + (i, amount)] += 1
    # These Extreme mechanics use their authored timeline damage directly.
    # Check each actor, potency and phase count separately from historical remaps.
    expected_fallbacks = Counter({
        (295, 211, 1185, 50, 0, 1359, 130): 1,
        (295, 211, 1185, 50, 0, 1677, 130): 1,
        (295, 211, 1185, 50, 0, 1532, 180): 2,
        (296, 248, 1801, 50, 0, 1465, 60): 1,
        (296, 248, 1801, 50, 0, 1466, 85): 1,
        (296, 248, 1801, 50, 0, 1467, 160): 1,
        (296, 248, 1801, 50, 0, 1468, 160): 1,
        (296, 248, 1801, 50, 0, 1473, 250): 1,
        (297, 1568, 1646, 50, 0, 1382, 145): 1,
        (297, 1569, 1645, 50, 0, 1380, 135): 1,
        (297, 245, 1644, 50, 0, 1550, 110): 1,
        (297, 245, 1644, 50, 0, 1554, 230): 1,
        (297, 245, 1644, 50, 0, 1671, 140): 1,
        (297, 1536, 2091, 50, 0, 1555, 180): 1,
    })
    assert fallbacks == expected_fallbacks, (
        f'extra={fallbacks - expected_fallbacks}', f'missing={expected_fallbacks - fallbacks}')
    assert (374, 2987, 2832, 50, 0, 2278, 95) in keys
    assert len(active) == 23 and active.isdisjoint(z for z, _ in ROUTES.values())
    print(f'{len(active)} original trial territories, {len(DUTIES)} profiled territories, '
          f'{len(covered)} actors, {len(rows)} exact keys, {len(restored)} previously empty attacks')


if __name__ == '__main__':
    audit()
