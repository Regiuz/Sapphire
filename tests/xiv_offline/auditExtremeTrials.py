"""Regression anchors from historical resource and cast events. See ExtremeTrialMechanics.md."""

from collections import Counter
import json
from pathlib import Path


# Timeline, measured maximum HP by actor slot, example (action, delay from eligibility).
# None denotes an unmeasured add. Include it to catch accidental slot changes.
REFERENCES = {
    'IfritExtreme': ([334804] + [5333] * 12 + [17223], (1529, 10500)),
    'TitanExtreme': ([366057, None, None, 62643, 3778], (1467, 8414)),
    'GarudaExtreme': ([295440, 26863, 30141, 1750, 2000] + [1750] * 5, (1380, 4020)),
    'GoodKingMoggleMog': ([336915, 21918, 21918] + [19501] * 5, (2067, 5325)),
    'LeviathanExtreme': ([342860, 342860, 22362, 10167, 17279, 30474] +
                          [17279] * 3 + [30474] * 3 + [10167], (2088, 27011)),
    'RamuhExtreme': ([570573] + [19390] * 6, (2288, 4339)),
    'ShivaExtreme': ([704917] + [25168] * 4, (3041, 16895)),
    'RavanaExtreme': ([1683520, 5280, 5280, 28960] + [5280] * 7 + [28960], (3743, 6874)),
    'VunduBoarders': ([77280, 46400], (4029, 9483)),
    'ChitinCarapace': ([126720], None),
    'Sanuwa': ([258720, 258720], (4031, 16000)),
    'BismarckExtreme': ([284800, 106400, 77280, 46400, 106400], (5061, 12120)),
    'KingThordan': ([2208960], (5252, 12821)),
    'KnightsOfTheRound': ([219040, 219040, 184480], (5264, 0)),
    'ThordansReign': ([2208960, None, None], (5255, 34987)),
    'Sephirot': ([3308800], (5480, 10875)),
    'SephirotSeeds': ([105600, 16480, 16480] * 2, (5512, 8200)),
    'SephirotAscendant': ([3308800], (5492, 32413)),
    'Nidhogg': ([3192000], (6037, 6706)),
    'ShadowDragons': ([208000] * 3, (6051, 6000)),
    'Dragonsong': ([3192000, 403200, 403200], (6061, 67082)),
    'FinalChorus': ([3192000], (6072, 5013)),
}

FORMS = {'ThordansReign': 70, 'SephirotAscendant': 64, 'Dragonsong': 80, 'FinalChorus': 55}
FIELDS = {1359: 12, 1677: 1, 1468: 4, 1470: 5, 1671: 1, 6045: 2, 6047: 1}


def audit_extremes(data):
    checked = Counter()
    duties = {'theBowlofEmbersExtreme', 'theNavelExtreme', 'theHowlingEyeExtreme',
              'raid20012', 'raid20018', 'raid20023', 'raid20025', 'raid20032',
              'raid20034', 'raid20036', 'raid20038', 'raid20040'}
    for path in (data / 'encounterTimelines/dungeons').glob('*/*.json'):
        if path.parent.name not in duties or path.stem == 'route':
            continue
        checked[path.stem] += 1
        trial = json.loads(path.read_bytes())
        expected, anchor = REFERENCES[path.stem]
        actors = sorted(trial['actors'], key=lambda a: a['id'])
        assert len(actors) == len(expected), path
        for actor, hp in zip(actors, expected):
            assert hp is None or actor['hp'] == hp, (path, actor['layoutId'], hp)
        boss = actors[0]
        if path.stem in FORMS:
            assert boss['initialHp'] * 100 == boss['hp'] * FORMS[path.stem], path
            for wave in trial.get('waves', []):
                assert wave['hpMax'] < FORMS[path.stem], (path, wave)
        actions = trial.get('actions', [])
        assert not anchor or any((a['actionId'], a['initialDelayMs']) == anchor for a in actions), path
        fields = {a['name'] for a in boss['subactors']}
        for rule in actions:
            for index in range(FIELDS.get(rule['actionId'], 0)):
                assert f'Field{index}' in fields, (path, rule['actionId'], index)
            delays = [rule['initialDelayMs'], *rule.get('additionalDelaysMs', [])]
            assert delays == sorted(set(delays)), (path, delays)
            assert rule.get('once') or delays[-1] - delays[0] < rule['cooldownMs'], (path, delays)
    assert checked == Counter(REFERENCES.keys()), checked
    print(f'{len(checked)} Extreme timeline checks passed')


if __name__ == '__main__':
    audit_extremes(Path(__file__).resolve().parents[2] / 'data')
