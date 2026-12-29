#!/bin/sh
# Is DIR Aurora at the pinned commit with every port/aurora-patches/*.patch applied? Prints what is
# missing and fails if not. Used by tools/{linux,macos}/build.sh (which then patch again),
# container_build.sh and host_build.sh (which stop); tools/windows/build.ps1 has its own copy.
#   tools/port/check_aurora.sh DIR
# FE10_AURORA_UNCHECKED=1: accept any Aurora (your own changes to it, another commit).
[ -z "${FE10_AURORA_UNCHECKED:-}" ] || exit 0
A=$(cd "$1" 2>/dev/null && pwd) || { echo "   no Aurora in $1"; exit 1; }
cd "$(dirname "$0")/../.." || exit 1
ROOT=$PWD
# without its own .git, git would look at this repository instead and pass every patch
[ -e "$A/.git" ] || { echo "   $A is not a git checkout"; exit 1; }
g() { git -c "safe.directory=*" -C "$A" "$@"; }   # in a container the folder can belong to another user
want=$(sed -n 's/^AURORA_COMMIT="\(.*\)"/\1/p' tools/linux/build.sh)
have=$(g rev-parse HEAD) || exit 1
[ "$have" = "$want" ] || { echo "   Aurora is at $have, not at $want"; exit 1; }
rc=0
for p in port/aurora-patches/*.patch; do
    g apply -R --check "$ROOT/$p" >/dev/null 2>&1 || { echo "   $(basename "$p") is not applied"; rc=1; }
done
exit $rc
