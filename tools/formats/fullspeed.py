"""Windows 11 runs the processes of a program whose window is minimised or hidden on the efficiency
cores only (power throttling), and a mod build then takes almost twice as long. Child processes do
not inherit the setting that turns this off: every process of a build needs it."""
import os


def full_speed(process=None):
    """for this process, or a subprocess.Popen it has started; does nothing on other systems"""
    if os.name != "nt":
        return
    try:
        import ctypes

        class State(ctypes.Structure):
            _fields_ = [("Version", ctypes.c_ulong), ("ControlMask", ctypes.c_ulong), ("StateMask", ctypes.c_ulong)]

        k32 = ctypes.WinDLL("kernel32")
        k32.GetCurrentProcess.restype = ctypes.c_void_p
        k32.SetProcessInformation.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_void_p, ctypes.c_ulong]
        s = State(1, 1, 0)   # PROCESS_POWER_THROTTLING_EXECUTION_SPEED: under our control, off
        h = int(process._handle) if process is not None else k32.GetCurrentProcess()
        k32.SetProcessInformation(h, 4, ctypes.byref(s), ctypes.sizeof(s))   # 4 = ProcessPowerThrottling
    except (OSError, AttributeError):   # before Windows 10 1709
        pass
