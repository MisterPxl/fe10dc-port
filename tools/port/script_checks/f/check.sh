#!/bin/zsh
# Lot F in-game check (fe10.rng 1.1, docs/port/DOMAIN_SERVICES_PLAN.md).
# usage: tools/port/script_checks/f/check.sh OUT_DIR MODE
#   Three sessions with the input of run_lot.sh and this directory's bot.txt, rewind on:
#   s1 and s2 with the check mod in MODE (the same seed: their draws must be equal), and s0
#   without any mod. The state dumps after Edward's attack of s1 and s0 are compared with
#   tools/port/oracle/oracle.py: in mode 0 (mod-stream draws only) the game must not differ.
#   Also checks that res/expected.luau is what expected.py writes.
# Needs build/ci-gfx/fe10_host (or FE10_HOST) and orig/RFEE01/files (or FE10_DISC). Rev 0 timing.
set -e
ROOT=${0:A:h:h:h:h:h}
HERE=${0:A:h}
OUT=${1:?OUT_DIR}; MODE=${2:?MODE}; END=${3:-37000}
HOST=${FE10_HOST:-$ROOT/build/ci-gfx/fe10_host}; DISC=${FE10_DISC:-$ROOT/orig/RFEE01/files}
python3 -I "$HERE/expected.py" | cmp -s - "$HERE/res/expected.luau" && echo "PASS expected.luau: equal to expected.py" \
  || echo "FAIL expected.luau: differs from expected.py"
rm -rf "$OUT"; mkdir -p "$OUT"
P="3350:0x10:5,3850:0x100:5,4200:0x100:5,4600:0x100:5,5000:0x100:5,5400:0x100:5"
for ((f=5900; f<29080; f+=70)); do P="$P,$f:0x100:5"; done
run() {   # run SESSION MODON [HOOKS]
  local S=$OUT/$1
  mkdir -p "$S/user" "$S/mods"
  cp -R "$HERE" "$S/mods/f"; rm -f "$S/mods/f/bot.txt"
  if [[ $2 == 1 ]]; then
    printf '[mods]\nf = on\n[mod-config]\nf.mode = %s\nf.rewind = 1\nf.hooks = %s\n[rewind]\nenabled = on\nper_chapter = 0\n' "$MODE" "${3:-1}" > "$S/user/settings.ini"
  else
    printf '[mods]\nf = off\n[rewind]\nenabled = on\nper_chapter = 0\n' > "$S/user/settings.ini"
  fi
  sed "s|@OUT@|$S|g" "$HERE/bot.txt" > "$S/bot.txt"
  (cd "$ROOT" && env FE10_USER_DIR="$S/user" FE10_NAND_DIR="$S/nand" FE10_MODS_DIR="$S/mods" FE10_FAST=1 FE10_OFFSCREEN=1 \
    FE10_AUTOPRESS="$P" FE10_BOT="$S/bot.txt" FE10_SHOT_DIR="$S" FE10_CLOSE_FRAME=$END FE10_QUIT_FRAME=$((END + 600)) \
    "$HOST" --fe10-game-session "$DISC" > "$S/game.log" 2>&1 || true)
}
run s1 1; run s2 1; run s0 0; run s3 1 0   # one at a time: the bot's input timing suffers under load
for s in s1 s2 s3; do
  echo "== $s"
  grep -E "mod 'f' (info: (PASS|FAIL|f=[0-9]+ (marker|SKIP))|warn|error)|script mod 'f' failed" "$OUT/$s/game.log" \
    | sed -E "s/^fe10: mod '[^']*' info: //"
done
echo "== s0"; grep -E "fe10-bot: (did|rewind [0-9])|MARK" "$OUT/s0/game.log" | head -20
d1=$(grep -E "seeded draws|draws after rewind|stream after|rewind restored" "$OUT/s1/game.log" | sed -E 's/.*(PASS|FAIL)/\1/')
d2=$(grep -E "seeded draws|draws after rewind|stream after|rewind restored" "$OUT/s2/game.log" | sed -E 's/.*(PASS|FAIL)/\1/')
[[ -n "$d1" && "$d1" == "$d2" ]] && echo "PASS two sessions, same seed: same mod-stream draws ($(echo "$d1" | wc -l | tr -d ' ') lines)" \
  || echo "FAIL two sessions: mod-stream draws differ"
for s in s1 s0; do grep -E "fe10-bot: did" "$OUT/$s/game.log" | sed -E 's/^.*fe10-bot: //' > "$OUT/$s.did"; done
cmp -s "$OUT/s1.did" "$OUT/s0.did" && echo "PASS bot actions with and without the mod: $(head -1 "$OUT/s1.did")" \
  || echo "INFO bot actions differ: $(cat "$OUT/s1.did" | tr '\n' ';') / $(cat "$OUT/s0.did" | tr '\n' ';')"
# gamestate.h94 (3 u16) differs between two sessions without any mod: session noise.
# units.*.raw[0x0b0] and mind[0x000] hold host heap addresses (little-endian 64-bit pointers of the
# port): they move with the host heap layout of a session, never game state. Ignored (HOSTPTR=1).
cmpdump() {   # cmpdump NAME A B: oracle.py compare of two dumps; prints its summary, returns its status
  [[ -f "$OUT/$2/$1.fe10dump" && -f "$OUT/$3/$1.fe10dump" ]] || { echo "  dump missing"; return 2; }
  local IGN=(--ignore 'gamestate.h94')
  [[ -n "$HOSTPTR" ]] && IGN+=(--ignore 'units.*.raw[[]0x0b0]' --ignore 'mind[[]0x000]')
  python3 -I "$ROOT/tools/port/oracle/oracle.py" compare "${IGN[@]}" "$OUT/$2/$1.fe10dump" \
    "$OUT/$3/$1.fe10dump" > "$OUT/oracle_$1_$2_$3.txt" 2>&1 && R=0 || R=$?
  grep -E "values compared|rng:|^  [a-z]" "$OUT/oracle_$1_$2_$3.txt" | head -14 | sed 's/^/  /'
  return $R
}
for s in s3 s1; do
  echo "== after marker A: s0 (no mod) vs $s ($([[ $s == s3 ]] && echo 'mod-stream draws only' || echo 'with hook handlers'))"
  HOSTPTR=1 cmpdump after-A s0 $s && R=0 || R=$?
  if [[ $MODE == 0 ]]; then
    # oracle.py reports the RNG on its own line (not in its exit status): it must be the same state
    [[ $R == 0 ]] && grep -q "rng:.*same state" "$OUT/oracle_after-A_s0_$s.txt" \
      && echo "PASS game state after the mod's draws equal to a session without the mod ($s, oracle.py, same RNG state)" \
      || echo "FAIL game state after the mod's draws differs ($s, oracle.py exit $R)"
  else
    echo "INFO mode 1 (advance): oracle.py exit $R, expected 1 rnd() call apart"
  fi
done
# After the attack and the enemy phase (the AI draws on its own thread): information only.
echo "== after the attack and the enemy phase, INFO"
for p in "s0 s3" "s0 s1" "s1 s2"; do set -- ${=p}; echo " $1 vs $2"; HOSTPTR=1 cmpdump after-attack $1 $2 | grep -E "values|rng:|units\.[0-9]+\.hp" || true; done
