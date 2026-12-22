"""Counts the colours of the pictures of make.py in the screenshots of a run.
usage: look.py GAME_LOG SHOT_FOLDER"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from shots import look

look(sys.argv[1], sys.argv[2], {'magenta': (255, 0, 255), 'green': (0, 200, 0), 'cyan': (0, 230, 230), 'orange': (255, 128, 0)},
     {'nell': ('magenta', 'green'), 'ivo': ('cyan', 'orange')}, 60, 4)
