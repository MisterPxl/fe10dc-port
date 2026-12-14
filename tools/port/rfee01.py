"""RFEE01 native builds use Rev 1 symbol names and host handles for both US discs.

Only dtk and raw DOL reads use physical Rev 0 addresses. Keep its split outside
the Rev 1 decompilation build so the two cannot accidentally share assembly.
"""
import argparse
import hashlib
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
REV0 = '1accc9a2d2dfaa00ba7aed41b53823876e328eb0'
REV1 = 'd1b8deabfec5a96bf38945665ffe203867612c1c'
DOL = Path('orig/RFEE01/sys/main.dol')
CONFIG = Path('config/RFEE01')
SPLIT = Path('build/RFEE01-rev0')

# Rev 1 start -> Rev 0 size. The four short routines each grew by 0x10,
# fn_80198CC0 grew by 0x68. TRKAccessFile follows different alignment padding.
SIZES = {0x80006A0C: 0x10, 0x80006A64: 0x110, 0x80006B84: 0x134,
         0x80006CC8: 0x20, 0x80198CC0: 0x1B04}
# (start in the native build's address space, amount to subtract for Rev 0)
OFFSETS = (
    (0x80006A2C, 0x10), (0x80006B84, 0x20), (0x80006CC8, 0x30),
    (0x80006CF8, 0x40), (0x8019A82C, 0xA8), (0x8029A0F0, 0xB0),
    (0x803609A0, 0xA0),  # .ctors through .data
    (0x803B6700, 0x80),  # .bss and all small data sections
)


def physical(address):
    for start, offset in reversed(OFFSETS):
        if address >= start:
            return address - offset
    return address


def canonical(address):
    for start, offset in reversed(OFFSETS):
        if address >= start - offset:
            return address + offset
    return address


def revision(dol):
    if not Path(dol).is_file():
        raise SystemExit(f'Missing {dol}. Run the platform build script with your US disc.')
    digest = hashlib.sha1(Path(dol).read_bytes()).hexdigest()
    if digest == REV0:
        return 0
    if digest == REV1:
        return 1
    raise SystemExit(f'Unsupported main.dol (SHA-1 {digest}). Expected RFEE01 Rev 0 or Rev 1.')


def validate_tree():
    rev = revision(DOL)
    with DOL.with_name('boot.bin').open('rb') as f:
        header = f.read(8)
    # sys/boot.bin is the partition header: its version byte stays 0 on a Rev 1 disc.
    if len(header) != 8 or header[:6] != b'RFEE01' or header[7] > rev:
        raise SystemExit(f'Expected RFEE01 Rev {rev} in sys/boot.bin to match sys/main.dol.')
    return rev


def write_config(directory):
    def move(match):
        return f'0x{physical(int(match[0], 16)):08X}'

    symbols = []
    for line in (CONFIG / 'symbols.txt').read_text().splitlines(keepends=True):
        match = re.search(r'(?<=:)0x[0-9A-Fa-f]{8}', line)
        if match:
            addr = int(match[0], 16)
            line = line[:match.start()] + move(match) + line[match.end():]
            if addr in SIZES:
                line = re.sub(r'size:0x[0-9A-Fa-f]+', f'size:0x{SIZES[addr]:X}', line)
        symbols.append(line)
    (directory / 'symbols.txt').write_text(''.join(symbols))
    splits = (CONFIG / 'splits.txt').read_text()
    splits = re.sub(r'(?<=:)0x[0-9A-Fa-f]{8}', move, splits)
    splits = re.sub(r'([.]ctors\s+type:rodata align:)4\b', r'\g<1>32', splits)
    splits = re.sub(r'([.]bss\s+type:bss align:)32\b', r'\g<1>64', splits)
    (directory / 'splits.txt').write_text(splits)
    config = (CONFIG / 'config.yml').read_text().replace(REV1, REV0).replace('Rev 1', 'Rev 0')
    config = config.replace('config/RFEE01/', directory.as_posix() + '/')
    (directory / 'config.yml').write_text(config)


def split_rev0(dtk):
    fingerprint = hashlib.sha256(Path(__file__).read_bytes())
    for name in ('config.yml', 'symbols.txt', 'splits.txt'):
        fingerprint.update((CONFIG / name).read_bytes())
    stamp = SPLIT / 'inputs.sha256'
    if (SPLIT / 'asm').is_dir() and stamp.exists() and stamp.read_text() == fingerprint.hexdigest():
        return
    SPLIT.parent.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=SPLIT.parent) as tmp:
        directory = Path(tmp).resolve().relative_to(ROOT)
        write_config(directory)
        subprocess.run([dtk, 'dol', 'split', '--no-update', directory / 'config.yml', directory / 'out'], check=True)
        if SPLIT.exists():
            SPLIT.rename(directory / 'old')
        (directory / 'out').rename(SPLIT)
        stamp.write_text(fingerprint.hexdigest())


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--dtk', required=True)
    args = parser.parse_args()
    rev = validate_tree()
    print(f'RFEE01 Rev {rev}', flush=True)
    if rev == 0:
        split_rev0(args.dtk)
    elif not Path('build/RFEE01/asm').is_dir():
        subprocess.run([args.dtk, 'dol', 'split', '--no-update', CONFIG / 'config.yml', 'build/RFEE01'], check=True)
