"""The mod builder's matrix and animation functions in C (mathfast.c, in lz10_fast.c's library).

F: {name: function}, or {} when the library is missing, this is another kind of Python, or a
function does not give exactly what Python gives; then gmodel.py and the battle_*.py
use their own versions of them. FE10_FAST=0 does the same by hand (lz10.py).
"""
import ctypes
import math
import os
import random
import struct
import sys
import sysconfig

from lz10 import fast_lib

API = ("PyFloat_FromDouble PyFloat_AsDouble PyList_New Py_IncRef Py_DecRef PyErr_Occurred PyErr_SetString "
       "PyDict_New PyDict_GetItem PyDict_SetItem PyDict_Next PyLong_AsLong PyLong_FromLong PyTuple_New "
       "PyTuple_SetItem PyBytes_FromStringAndSize PyBytes_AsString PyBytes_Size PyCFunction_NewEx").split()
KONST = (float, list, tuple, int, None, TypeError, "flags", "values", "channel", "keys", "const", "node", "curves", "still")

LIBM = "sin", "cos", "asin", "atan2", "tan"


def _load():
    lib = fast_lib()
    if (not lib or not hasattr(lib, "fe10_math")
            or sys.implementation.name != "cpython" or not (3, 8) <= sys.version_info[:2] <= (3, 14)
            or struct.calcsize("P") != 8 or sysconfig.get_config_var("Py_GIL_DISABLED")
            or hasattr(sys, "gettotalrefcount")):
        return {}
    crt = ctypes.CDLL("ucrtbase" if sys.platform == "win32" else None)
    m = ctypes.CDLL("libm.so.6") if sys.platform.startswith("linux") else crt
    adr = [ctypes.cast(getattr(ctypes.pythonapi, n), ctypes.c_void_p).value for n in API]
    adr += [ctypes.cast(getattr(m, n), ctypes.c_void_p).value for n in LIBM]
    r = random.Random(2)
    for n, p in zip(LIBM, adr[-len(LIBM):]):   # the C runtime Python's math uses?
        args = (ctypes.c_double,) * (1 + (n == "atan2"))
        f = ctypes.CFUNCTYPE(ctypes.c_double, *args)(p)
        for _ in range(100):
            x = [r.uniform(-1.0, 1.0) for _ in args]
            if f(*x) != getattr(math, n)(*x):
                return {}
    make = ctypes.PyDLL(lib._name, handle=lib._handle).fe10_math
    make.restype = ctypes.py_object
    make.argtypes = [ctypes.c_void_p * len(adr), ctypes.py_object * len(KONST)]
    return {k.decode(): f for k, f in make((ctypes.c_void_p * len(adr))(*adr), (ctypes.py_object * len(KONST))(*KONST)).items()}


def _same(f):
    """do the functions with a sine or a root in them give the bits Python gives here?"""
    r = random.Random(1)
    for _ in range(300):
        x, y, z, a = (r.uniform(-3.2, 3.2) for _ in range(4))
        c, s, t = math.cos(a), math.sin(a), 1 - math.cos(a)
        sy = max(-1.0, min(1.0, -x / 3))
        if f["euler_xyz"]([[y, 0.0, 0.0], [z, 0.0, 0.0], [x / 3, a, s]]) != [
                math.degrees(math.atan2(a, s)), math.degrees(math.asin(sy)), math.degrees(math.atan2(z, y))] and abs(sy) < 0.99999:
            return False
        n = math.sqrt(0.0 + x * x + y * y + z * z)
        if [w[0] for w in f["rot"]([[x, 1.0, 0.0], [y, 0.0, 1.0], [z, 0.0, 0.0]])] != [x / n, y / n, z / n]:
            return False
        if f["norm"]((x, y, z)) != [x / n, y / n, z / n]:
            return False
        if f["pivot"]([[x, y, z, a]] * 3, [s] * 12 + [c, s, t])[0][3] != 0.0 + x * c + y * s + z * t + a:
            return False
        if f["mul"]([[x, y, z]] * 3, [[a, s, c], [c, a, s], [t, c, a]])[2] != [
                0.0 + x * a + y * c + z * t, 0.0 + x * s + y * a + z * c, 0.0 + x * c + y * s + z * a]:
            return False
        b = math.radians(a)
        if f["mat_euler"](a, 0.0, 0.0)[1] != [0.0, math.cos(b), -math.sin(b), 0.0]:
            return False
        if f["euler_to_m"]((a, 0.0, 0.0))[1][1:] != [math.cos(b), 0.0 - math.sin(b)]:
            return False
    return True


try:
    F = _load()
    if F and not _same(F):
        F = {}
except Exception:  # noqa: BLE001
    F = {}
