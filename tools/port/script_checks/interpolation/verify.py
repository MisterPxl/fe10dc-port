"""Compare native map, weather and duel runs or measure Light on the wall."""
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'oracle'))
import compare
import extract
import memimg


def pointer(unit, field):
    return int.from_bytes(bytes.fromhex(unit[field]), 'little')


def actor_positions(image, state, count, selected, target=None):
    actors = [pointer(state['units'][str(i)]['raw'], '0x0b0') for i in range(1, count+1)]
    # Consecutive actors in these fixtures occupy 0x3f0 bytes apiece.
    if not (all(image.is_ptr(addr) for addr in actors)
            and actors == [actors[0] + i * 0x3f0 for i in range(count)]
            and pointer(state['mind'], '0x000') == actors[selected-1]
            and pointer(state['mind'], '0x004') == (actors[target-1] if target else 0)):
        sys.exit('Map actor references changed')
    positions = [image.read(a + 4, 12) for a in actors]
    if not all(positions):
        sys.exit('Missing actor positions')
    return positions


def animation_records(image, state, count):
    # Unit +0xdc points into big-endian animation data (UnitRef in mapunit.h).
    animations = []
    for index in range(1, count+1):
        unit = state['units'][str(index)]['raw']
        addr = pointer(unit, '0x0dc')
        if not image.is_ptr(addr):
            sys.exit('Missing unit animation record')
        aid = image.cstr(image.u32(addr, 'big'))
        model = image.cstr(image.u32(addr + 12, 'big'))
        if not aid or not aid.startswith('AID_') or not model:
            sys.exit('Invalid animation record')
        animations.append((aid, image.read(addr + 8, 4), model))
    return animations


def compare_map(folder, weather=False):
    runs = (folder / 'native', folder) if weather else (folder / '0', folder / '1')
    if weather:
        streams = [[(line.split()[3], line.split()[-1])
                    for line in (run / 'log').read_text(errors='replace').splitlines()
                    if line.startswith('fe10-bot: stir tick ')] for run in runs]
        if (len(streams[0]) != 14 or streams[0][0][1] != '00001234' or
                len({state for _, state in streams[0]}) < 3 or streams[0] != streams[1]):
            sys.exit('Missing or divergent weather RNG states')
        print('Matched all 14 game tick and randStir checkpoints')
    for sample, selected in [('before', 5), ('after', 5 if weather else 6)]:
        images = [memimg.load([str(run / f'{sample}.fe10dump')]) for run in runs]
        a, b = [extract.extract(img) for img in images]
        if actor_positions(images[0], a, 6, selected) != actor_positions(images[1], b, 6, selected):
            sys.exit('Actor positions changed')
        if animation_records(images[0], a, 6) != animation_records(images[1], b, 6):
            sys.exit('Map animation records changed')
        if not a.get('rng') or a['rng'] != b['rng']:
            sys.exit('RNG mismatch')
        result = compare.compare(a, b)
        print(compare.report(result, a, b, ('off', 'on'), 20))
        verified = {'mind[0x000]'}
        if not weather:  # The weather fixture also seeds the session words before New Game.
            verified.add('gamestate.h94')
        verified.update(f'units.{i}.raw[{k}]' for i in range(1, 7) for k in ('0x0b0', '0x0dc'))
        if any(path not in verified for path, _, _ in result.diffs):
            sys.exit(f'Unexpected differences in the {sample} map state')
        print(f'Verified {sample} map state, RNG, six actor positions, animations and selection')


def model_pack(image, unit):
    # The mounted fixture loads body.gs and skeleton.g from a relocated
    # pack. Match names, member offsets and lengths before comparing bytes.
    base = pointer(unit, '0x0e0')
    if not image.is_ptr(base) or image.read(base, 4) != b'pack':
        sys.exit('Missing mounted model pack')
    count = image.u16(base + 4, 'big')
    if not count or count > 256:
        sys.exit('Invalid model pack entry count')
    entries = {}
    for i in range(count):
        rec = base + 8 + 16*i
        name = image.cstr(image.u32(rec + 4, 'big'))
        addr = image.u32(rec + 8, 'big')
        size = image.u32(rec + 12, 'big')
        if (not name or name in entries or not image.is_ptr(addr) or addr < base
                or not size or not image.mapped(addr, size) or addr+size-base > 0x1000000):
            sys.exit('Invalid model pack member')
        entries[name] = (addr-base, size)
    if (entries.get('body.gs', (None,))[0] != pointer(unit, '0x070')-base-32
            or entries.get('skeleton.g', (None,))[0] != pointer(unit, '0x068')-base):
        sys.exit('Model and skeleton references do not point to the expected members')
    return base, entries


def compare_packs(img_a, unit_a, img_b, unit_b):
    base_a, entries = model_pack(img_a, unit_a)
    base_b, other = model_pack(img_b, unit_b)
    if entries != other:
        sys.exit('Model pack directory changed')
    # Loaded structures use host pointers alongside big-endian game data.
    # A changed word must point at the same byte of the same pack member.
    for name, (offset, size) in entries.items():
        a = img_a.read(base_a+offset, size)
        b = img_b.read(base_b+offset, size)
        if a == b:
            continue
        for j in range(0, size, 4):
            x, y = a[j:j+4], b[j:j+4]
            if x == y:
                continue
            for order in ('little', 'big'):
                addr = int.from_bytes(x, order) - base_a
                if (addr == int.from_bytes(y, order) - base_b
                        and any(p <= addr < p+n for p, n in entries.values())):
                    break
            else:
                sys.exit(f'Model data changed in {name} at {j:#x}')
    print(f'Verified {len(entries)} model pack members and internal references')


def check_state(folder, mounted):
    # The oracle compares Wii to host. Here both sides use little-endian
    # addresses, so even a subset of relocated pointers can be reported.
    image = memimg.load([str(folder / 'after.fe10dump')])
    state = extract.extract(image)
    # Canto leaves the active unit selected and clears the target.
    positions = actor_positions(image, state, 3, 1, None if mounted else 3)

    animations = animation_records(image, state, 3)
    return state, animations, positions, image


def compare_duel(folder, mounted=False):
    a, anim_a, pos_a, img_a = check_state(folder / '0', mounted)
    b, anim_b, pos_b, img_b = check_state(folder / '1', mounted)
    if pos_a != pos_b:
        sys.exit('Actor positions changed')
    if anim_a != anim_b:
        sys.exit('Unit animation records changed')
    if not a.get('rng') or a['rng'] != b['rng']:
        sys.exit('RNG mismatch')
    result = compare.compare(a, b)
    print(compare.report(result, a, b, ('off', 'on'), 20))
    verified = {'mind[0x000]', 'mind[0x004]'}
    verified.update(f'units.{i}.raw[{k}]' for i in (1, 2, 3) for k in ('0x0b0', '0x0dc'))
    if mounted:
        for i in (1, 2):
            x, y = a['units'][str(i)]['raw'], b['units'][str(i)]['raw']
            fields = ('0x068', '0x070', '0x0e0')
            if any(x[k] != y[k] for k in fields):
                compare_packs(img_a, x, img_b, y)
                verified.update(f'units.{i}.raw[{k}]' for k in fields)
    if any(path not in verified and path != 'gamestate.h94' for path, _, _ in result.diffs):
        sys.exit('Unexpected state differences')
    print('Verified RNG, three actor references, selections and animation records')


def wall_mean(path):
    # Left sixth of the hall, middle 60% vertically. Exclude HUD and floor.
    with path.open('rb') as f:
        if f.readline() != b'P6\n':
            sys.exit(f'Invalid PPM: {path}')
        w, h = map(int, f.readline().split())
        if f.readline() != b'255\n' or w < 6 or h < 5:
            sys.exit(f'Unexpected PPM format: {path}')
        rgb = f.read()
    if len(rgb) != w * h * 3:
        sys.exit(f'Incomplete PPM: {path}')
    rows = range(h // 5, h * 4 // 5)
    width = 3 * (w // 6)
    return sum(sum(rgb[y*w*3:y*w*3+width]) for y in rows) / (len(rows) * width)


def check_light(folder, frame):
    start = wall_mean(folder / f'shot_{frame-1}.ppm')
    end = wall_mean(folder / f'shot_{frame}.ppm')
    if end - start < 8:
        sys.exit('No strong illumination change. Check the impact frame in the effects trace.')
    for prefix in ('control_', ''):
        values = [wall_mean(folder / f'{prefix}{phase}_{frame}.ppm') for phase in ('q1', 'mid', 'q3')]
        print(prefix or 'interpolated', *(round(v, 2) for v in [start, *values, end]))
        fractions = [(v - start) / (end - start) for v in values]
        if prefix and fractions[0] < .8:
            sys.exit('Control did not show the abrupt illumination change')
        if not prefix and any(abs(v - i / 4) > .1 for i, v in enumerate(fractions, 1)):
            sys.exit('Unexpected illumination ramp')


if __name__ == '__main__':
    if len(sys.argv) == 2:
        compare_duel(Path(sys.argv[1]))
    elif len(sys.argv) == 3 and sys.argv[2] == '--map':
        compare_map(Path(sys.argv[1]))
    elif len(sys.argv) == 3 and sys.argv[2] == '--weather':
        compare_map(Path(sys.argv[1]), weather=True)
    elif len(sys.argv) == 3 and sys.argv[2] == '--mounted':
        compare_duel(Path(sys.argv[1]), mounted=True)
    elif len(sys.argv) == 3:
        check_light(Path(sys.argv[1]), int(sys.argv[2]))
    else:
        sys.exit('Usage: verify.py RUN_DIR [--mounted|--map|--weather] or verify.py CAPTURE_DIR LIGHT_IMPACT_FRAME')
