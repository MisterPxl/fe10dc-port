#!/usr/bin/env python3
"""Fetches the prebuilt nod library, which reads disc images (docs/port/DISC_IMAGE.md).

    python3 -I tools/port/fetch_nod.py [--platform linux|macos|windows] [--archive FILE] [--out build/tools/nod]

Writes libnod.so, libnod.dylib or nod.dll to the output folder. The archive comes from the release
page of https://github.com/encounter/nod (or --archive, for builds without network) and must have
the SHA-256 below. Does nothing when the library is there already.
"""
import argparse, hashlib, io, os, sys, tarfile, urllib.request

TAG = 'v2.0.0-alpha.12'   # port/include/nod/nod.h is the header of this version
URL = 'https://github.com/encounter/nod/releases/download/%s/%s'
FILES = {   # archive, its SHA-256, member, written as
    'linux': ('libnod-linux-x86_64.tar.gz', '920adb1d2386c8728e0521f8d52809057c04bd46913433a0000ee0931d08d69f',
              'lib/libnod.so', 'libnod.so'),
    'macos': ('libnod-macos-arm64.tar.gz', '00c0625f0061b1d5c2211504bc971bd0740092d4018098f541f1941f2ac38b7d',
              'lib/libnod.dylib', 'libnod.dylib'),
    'windows': ('libnod-windows-x86_64.tar.gz', 'c9dfecf8e52066a5222f3cb1cad18d0740c958ce65bf60cb84e780a3856ed881',
                'bin/nod.dll', 'nod.dll'),
}


def main():
    root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    here = {'darwin': 'macos', 'win32': 'windows'}.get(sys.platform, 'linux')
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--platform', choices=sorted(FILES), default=here)
    ap.add_argument('--archive')
    ap.add_argument('--out', default=os.path.join(root, 'build', 'tools', 'nod'))
    a = ap.parse_args()
    name, sha, member, lib = FILES[a.platform]
    dst, stamp = os.path.join(a.out, lib), os.path.join(a.out, lib + '.version')
    if os.path.isfile(dst) and os.path.isfile(stamp):
        with open(stamp, encoding='utf-8') as f:
            if f.read().strip() == sha:
                return 0
    if a.archive:
        with open(a.archive, 'rb') as f:
            data = f.read()
    else:
        with urllib.request.urlopen(URL % (TAG, name), timeout=60) as r:
            data = r.read()
    got = hashlib.sha256(data).hexdigest()
    if got != sha:
        sys.exit('error: SHA-256 of %s differs (%s)' % (name, got))
    with tarfile.open(fileobj=io.BytesIO(data)) as t:
        lib_data = next(t.extractfile(m).read() for m in t if os.path.normpath(m.name) == os.path.normpath(member))
    os.makedirs(a.out, exist_ok=True)
    with open(dst + '.tmp', 'wb') as f:
        f.write(lib_data)
    os.chmod(dst + '.tmp', 0o755)
    os.replace(dst + '.tmp', dst)
    with open(stamp, 'w', encoding='utf-8') as f:
        f.write(sha + '\n')
    print('nod %s: %s' % (TAG, dst))
    return 0


if __name__ == '__main__':
    sys.exit(main())
