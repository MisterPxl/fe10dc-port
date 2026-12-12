"""Bot script for one or more chapters, started from a chapter save (FE10_NAND_TEMPLATE).

    python3 tools/port/bot/chapter.py [--base] [--chapters K] [--turns N] [--weaken HP] [--need PERSON] [--acts "U RMIN RMAX;..."]

--base      the save opens in the base camp: wait for its menu, dismiss popups, pick End (one up from Items)
--chapters  play K chapters in a row: when the next base camp menu shows up, `need` jumps to the next
            "label tail", which picks End again (no saving needed)
--need      person record address (from dump) of a unit that is deployed once the map is playable
            (default Micaiah); waits through tutorial demos, which swap the unit table
--need-later  the same for the 2nd chapter on (default: --need); 0 = any deployed player unit
            (Micaiah is not deployed in every Part I map)
--weaken    test shortcuts: cap the hp of army 1 and refill the player units before every turn (0 = off)
            (also `guard 1`, which keeps them alive through the enemy phase; --no-guard turns that off)
--verify    write vtest / btest data for ppcdiff.py at the start of chapter N to DIR/mN and DIR/mNb
--acts      unit list; units that are missing or not on the player side are skipped
"""
import argparse

ap = argparse.ArgumentParser()
ap.add_argument('--base', action='store_true')
ap.add_argument('--chapters', type=int, default=1)
ap.add_argument('--goto', default='', help='"U X Y [PERSON [MINHP [CHAPTER]]];...": walk unit U to the Seize / Arrive tile X,Y each turn (C01xx event[location ...] gf_complete); CHAPTER: only in that chapter id (C0102 = 1-1 = 2)')
ap.add_argument('--turns', type=int, default=40)   # chapters can follow each other without a base: the loop just goes on
ap.add_argument('--weaken', type=int, default=3)
ap.add_argument('--winafter', type=int, default=0, help='test shortcut: from that turn of a map on (game turn counter), set gf_complete at the start of every player phase (maps the bot cannot win)')
ap.add_argument('--no-guard', action='store_true')
ap.add_argument('--verify', default='', metavar='DIR')
ap.add_argument('--rnglow', action='store_true', help='test shortcut: the game RNG returns 0 (every hit lands; 2-1 carriers must not escape)')
ap.add_argument('--need', default='0x80908440')   # Micaiah (her death ends the game anyway); 0 = any deployed player unit (Part 2 on)
ap.add_argument('--need-later', default=None)
ap.add_argument('--acts', default=';'.join(f'{u} 1 2 0 8' for u in range(1, 41)))
a = ap.parse_args()

# basemenu: cancel through base conversations and popups until the plain base menu answers a cancel
# with its 'next chapter?' prompt (closed again); End is one up from Items and asks the same prompt
END = ['basemenu 1', 'press 0x8 4 60', 'press 0x100 4 300']   # the next-chapter prompt: left is Yes
# saving happens on the battle preparations screen (need: Save into the slot below, then Fight)
# base camp: Save into the slot under the cursor first (its prompt starts on No: left is Yes), so a later run starts here
SAVE_END = ['basemenu', 'basepick Save', 'wait 600', 'shot', 'press 0x100 4 400', 'shot', 'press 0x8 4 60', 'press 0x100 4 900', 'shot',
            'press 0x100 4 300', 'press 0x200 4 300', 'press 0x200 4 300', 'shot'] + END
L = ['wait 1500'] + (['rnglow 1'] if a.rnglow else [])
if a.base:
    L += ['untilmenu 0 300 1 End'] + END
for ch in range(a.chapters):
    if ch:
        L += ['label tail', 'log next chapter'] + SAVE_END   # need jumped here from the base camp menu
    need = a.need if ch == 0 or a.need_later is None else a.need_later
    L += [f'need {need} 40 60000 1'] + ['press 0x200 4 60'] * 3 + ['shot', 'dump']
    if a.verify:
        L += [f'vtest {a.verify}/m{ch + 1} 200', f'btest {a.verify}/m{ch + 1}b 20 20']
    for t in range(a.turns):
        if a.weaken:
            L += [f'weaken 1 {a.weaken}'] + ([] if a.no_guard else ['guard 1']) + ['heal 0 120', 'heal 2 120']   # green allies count too (Tauroneo, Frieda in 1-7)
        # battle save at the start of each player phase (later the turn may already have ended by itself) (map menu, Battle Save, 'Battle Save?' starts on No: left is Yes)
        L += ['press 0x200 4 40', 'press 0x200 4 40', 'pick 0x800 Battle Save', 'wait 300', 'press 0x8 4 60', 'shot',
              'press 0x100 4 900', 'shot', 'press 0x100 4 300', 'shot', 'press 0x200 4 200', 'press 0x200 4 200']
        if a.winafter:
            L.append(f'winafter {a.winafter}')   # by the game's turn counter: a new chapter starts over
        for g in filter(None, a.goto.split(';')):
            L.append(f'goto {g}')
        for act in a.acts.split(';'):
            L.append(f'act {act}')
        if a.weaken:   # once more right before the enemy phase (c41: Micaiah died in it)
            L += ['heal 0 120', 'heal 2 120']
        L += ['dump', 'press 0x200 4 40', 'press 0x200 4 40', 'pick 0x800 End', 'press 0x100 4 60', 'nextturn 60000', f'need {need}', 'dump', 'shot']
L += ['label tail', 'shot', 'wait 60', 'dump', 'quit']
print('\n'.join(L))
