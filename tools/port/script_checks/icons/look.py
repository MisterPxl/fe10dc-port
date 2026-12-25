"""Counts the colours of the icons of make.py in the screenshots of a run.
usage: look.py GAME_LOG SHOT_FOLDER"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from shots import look

knife, lamp = ('magenta', 'green'), ('cyan',)
look(sys.argv[1], sys.argv[2], {'magenta': (255, 0, 255), 'green': (0, 200, 0), 'cyan': (0, 230, 230)},
     {'knife': knife, 'lamp': lamp, 'both': knife + lamp}, 40, 2)
