"""Writes recipes for battle models, from the player's disc. usage: recipes.py REPO DISC_FILES ART_FOLDER"""
import os
import sys

repo, disc, art = sys.argv[1:]
sys.path.insert(0, os.path.join(repo, 'tools', 'mods'))
import model_recipe  # noqa: E402
from model_kit import Kit, hsv  # noqa: E402

os.makedirs(art, exist_ok=True)
HUES = {'red': [(0, (40, 6, 8)), (.3, (150, 24, 24)), (.8, (250, 120, 100))], 'green': [(0, (6, 34, 10)), (.3, (30, 130, 50)), (.8, (130, 240, 130))]}


def write(name, kit):
    with open(os.path.join(art, name + '.model'), 'wb') as f:
        f.write(kit.recipe(kit.body()))


# Two fighters out of the same model: one with red armour and no shield, one with green armour.
for name, colours in HUES.items():
    kit = Kit(os.path.join(disc, 'zu/armUg'))
    for i, picture in enumerate(kit.first[1:3], 1):
        h = hsv(picture)
        kit.tint(i, (h[..., 0] > .54) & (h[..., 0] < .78) & (h[..., 1] > .30), colours, 1.45)
    if name == 'red':
        kit.drop('shield')
    write(name, kit)
# One that has no motions for a lance.
kit = Kit(os.path.join(disc, 'zu/swoUw'))
kit.scale(1, None, (.5, .5, .5))
write('sword', kit)
# Two that must be refused: with the disc's data in it, and for another disc.
body = kit.body()
paths = ['zu/swoUw/pack.cmp', 'zu/swoUw/wayu.tpl']
with open(os.path.join(art, 'copy.model'), 'wb') as f:
    f.write(model_recipe.write(paths, disc, body, [(1, body)], (), []))
right = model_recipe.source
model_recipe.source = lambda files, path: right(files, path)[:-1] + b'?'
with open(os.path.join(art, 'other.model'), 'wb') as f:
    f.write(model_recipe.write(paths, disc, body, [(0, 0, 0, len(body))], (), []))
