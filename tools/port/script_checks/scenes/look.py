"""Counts the colours of the pictures of make.py in the screenshots of a run.
usage: look.py GAME_LOG SHOT_FOLDER"""
import itertools
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from shots import look

colours = {'yellow': (240, 240, 0), 'blue': (0, 0, 220), 'magenta': (255, 0, 255), 'green': (0, 200, 0), 'red': (220, 0, 0)}
# The name of a shot ends with the colours that it shows.
wanted = {''.join(c): c for n in range(len(colours) + 1) for c in itertools.permutations(colours, n)}
look(sys.argv[1], sys.argv[2], colours, wanted, 60, 4, ('green', 'red'))  # the eyes blink whenever they like
