"""Check raid routes, encounters, layouts, actors, actions and arenas."""
from collections import Counter
import json
import math
from pathlib import Path


def _finite(value):
    return (isinstance(value, (int, float)) and not isinstance(value, bool)
            and math.isfinite(value))


def _load_layouts(data, territory, prefix):
    path = data / 'bnpcs' / prefix / (prefix + '.json')
    layouts = {}
    for group in json.loads(path.read_bytes()).values():
        for field in ('territoryId', 'territory'):
            if field in group:
                assert str(group[field]) == str(territory), (path, field, group[field])
        for lid, layout in group.get('bnpcs', {}).items():
            assert int(lid) not in layouts, (path, lid)
            layouts[int(lid)] = layout
    return layouts


def _check_arena(arena, path):
    assert isinstance(arena, dict), (path, 'arena')
    kind = arena.get('type')
    center = arena.get('center')
    assert (isinstance(center, (list, tuple)) and len(center) == 3
            and all(_finite(v) for v in center)), (path, center)
    assert kind == 'cylinder', (path, kind)
    for field in ('height', 'radius'):
        assert _finite(arena[field]) and arena[field] > 0, (path, field)


def _audit_timeline(layouts, timeline, path):
    assert timeline['key'] == path.stem
    arena = timeline['arena']
    _check_arena(arena, path)
    participating = set()
    seen = set()
    actor_layouts = []
    for actor in timeline.get('actors', []):
        lid = actor.get('layoutId')
        assert lid in layouts, (path, actor.get('name'), lid)
        layout = layouts[lid]
        base = layout['baseInfo']
        assert base['baseId'] and base['nameId'] and base['instanceId'] == lid, (path, lid)
        assert lid not in seen and actor['hp'] > 0, (path, lid)
        seen.add(lid)
        binding = actor['binding']
        assert binding['reserveLayout'] and binding['activation'] in ('initial', 'timeline')
        base_id, name_id = base['baseId'], base['nameId']
        has_base, has_name = 'baseId' in actor, 'nameId' in actor
        assert has_base == has_name, (path, lid)
        if has_base:
            assert binding['activation'] == 'timeline', (path, lid)
            assert all(isinstance(actor[k], int) and not isinstance(actor[k], bool)
                       and actor[k] > 0 for k in ('baseId', 'nameId')), (path, lid)
            base_id, name_id = actor['baseId'], actor['nameId']
        pos = binding.get('position', base['position'])
        # The client stores the stomach and the Black Hole below the main
        # platform. The server tests the cylinder horizontally and vertically.
        dx = pos[0] - arena['center'][0]
        dz = pos[2] - arena['center'][2]
        assert math.hypot(dx, dz) < arena['radius'], (path, lid, pos)
        assert abs(pos[1] - arena['center'][1]) < arena['height'], (path, lid, pos)
        assert _finite(base.get('level')) and base['level'] > 0, (path, lid, base.get('level'))
        participating.add((base_id, name_id))
        if binding['activation'] == 'timeline':
            actor_layouts.append(lid)
    assert len(seen) > len(actor_layouts), path
    used = set()
    prior_waves = []
    for wave in timeline.get('waves', []):
        if 'source' in wave:
            assert wave['source'] in seen - set(actor_layouts) and 0 < wave['hpMax'] <= 100, path
        wave_actors = wave.get('actors', [])
        protectors = wave.get('protectors', [])
        assert len(wave_actors) == len(set(wave_actors)), (path, wave_actors)
        assert set(protectors) <= set(wave_actors), path
        reuse = wave.get('reuseDefeated', False)
        source = wave.get('source')
        for lid in wave_actors:
            assert lid in actor_layouts, (path, lid)
            if lid in used:
                repeat_protector = (
                    reuse and wave.get('holdSource') and source
                    and lid in protectors
                    and any(prior.get('holdSource')
                            and prior.get('source') == source
                            and lid in prior.get('protectors', [])
                            for prior in prior_waves))
                assert repeat_protector, (path, lid)
            used.add(lid)
        prior_waves.append(wave)
    assert used == set(actor_layouts), (path, actor_layouts, sorted(used))
    assert Counter((p['baseId'], p['nameId']) for p in timeline['combatProfiles']) == Counter(participating), path
    for field in ('combatProfiles', 'actions'):
        for entry in timeline.get(field, []):
            key = (entry.get('baseId'), entry.get('nameId'))
            assert key in participating, (path, field, key)
            if field == 'actions':
                assert entry['actionId'] > 0 and entry['fallbackPotency'] > 0 and entry['cooldownMs'] > 0, path
    return seen


def audit_routes(data, routes, references, reference_territories):
    data = Path(data)
    dungeons = data / 'encounterTimelines' / 'dungeons'
    paths = {int(p.parent.name[4:]): p for p in dungeons.glob('raid*/route.json')}
    assert len(routes) == len(paths) == 52, (len(routes), len(paths))
    assert set(paths) == set(routes), (set(paths) ^ set(routes))
    encounters = profiles = actions = actors = 0
    evidence = Counter()
    bindings = set()
    waves = holds = 0
    for content_id, (territory, prefix) in routes.items():
        route_path = paths[content_id]
        route = json.loads(route_path.read_bytes())
        layouts = _load_layouts(data, territory, prefix)
        assert layouts, route_path
        seen = set()
        mixed_wave_actors = set()
        steps = route['steps']
        keys = [step['encounter'] for step in steps if 'encounter' in step]
        assert keys and len(keys) == len(set(keys)), route_path
        assert {p.stem for p in route_path.parent.glob('*.json')} == set(keys) | {'route'}, route_path
        for seq, step in enumerate(steps, 1):
            assert step['sequence'] == seq and bool(step.get('objects')) != bool(step.get('encounter')), step
            if 'checkpoint' in step:
                assert step['destination'] == step['checkpoint'], step
            if step.get('objects') or 'destination' in step:
                destination = step.get('destination')
                assert (isinstance(destination, (list, tuple)) and len(destination) == 3
                        and all(_finite(v) for v in destination)), (route_path, step)
            if 'encounter' not in step:
                continue
            timeline_path = route_path.with_name(step['encounter'] + '.json')
            assert timeline_path.is_file(), timeline_path
            timeline = json.loads(timeline_path.read_bytes())
            # A cleared step moves the party to the NEXT arena.
            if seq > 1 and 'destination' in steps[seq - 2]:
                arrival = steps[seq - 2]['destination']
                arena = timeline['arena']
                assert math.dist(arena['center'], arrival) < arena['radius'], (timeline_path, arrival)
                assert abs(arena['center'][1] - arrival[1]) < arena['height'], (timeline_path, arrival)
            members = _audit_timeline(layouts, timeline, timeline_path)
            assert not seen.intersection(members), timeline_path
            seen.update(members)
            for wave in timeline.get('waves', []):
                waves += 1
                if any(lid < 81000000 for lid in wave['actors']):
                    mixed_wave_actors.update(wave['actors'])
                if wave.get('holdSource'):
                    assert wave.get('source') and wave.get('protectors'), timeline_path
                    holds += 1
            if territory in reference_territories:
                for rule in timeline['actions']:
                    key = (territory, rule['nameId'], rule['actionId'])
                    evidence[references.get(key, 'estimated')] += 1
            encounters += 1
            actors += len(timeline.get('actors', []))
            profiles += len(timeline.get('combatProfiles', []))
            actions += len(timeline.get('actions', []))
        created = {lid for lid in layouts if 81000000 <= lid < 82000000}
        if territory in reference_territories:
            assert created and created == seen, (route_path, created ^ seen)
        else:
            # Existing client layouts can need extra copies in a shared
            # add wave (Leviathan's Spumes and Ramuh's Arbiters).
            assert created <= mixed_wave_actors, (route_path, created - mixed_wave_actors)
        assert not bindings.intersection(created), route_path
        bindings.update(created)
    print(f'{len(bindings)} new actor bindings, {waves} waves, {holds} mandatory phases')
    print('Reference matches by era for the newly bound territories', dict(evidence))
    print(f'{len(routes)} raid routes, {encounters} encounters, {actors} actors, '
          f'{profiles} combat profiles, {actions} actions')
