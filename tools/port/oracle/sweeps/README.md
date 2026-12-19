# Oracle sweeps (port against Dolphin)

Scripts behind the `turns4.sh` and `act.sh` rows of [GAMEPLAY_VERIFY.md](../../../../docs/port/GAMEPLAY_VERIFY.md)
(round 10). They were local files until 2026-12-19. Windows, Git Bash.

Needs: a built `build/port-gfx` (`fe10_host.exe` and DLLs), Dolphin, the RFEE01 **Rev 1** image,
Python, and case saves (`FE10_US.dat`) in `build/oracle/case/<name>/`.

    export DOLPHIN_EXE=... FE10_ISO=... FE10_PY=...
    bash tools/port/oracle/sweeps/setup.sh
    bash build/oracle/turns4.sh b17 23      # case b17 = chapter id 0x17 (3-P), dumps turns 1-4
    bash build/oracle/act.sh b17 23         # replay the bot's actions in Dolphin

A case named `b<id>` is a base-camp save, any other name a preparations save (`base*` or `prep*`
bot scripts). Read the `.cmp` files with ORACLE.md ("What differs") beside them: the facing
differences of the action replay are made by the scripts (GAMEPLAY_VERIFY.md, round 10).
`mkact.py` turns the port's `did` log lines into the Dolphin script; the converter state of
2026-12-19 is the one in this folder, the earlier private copy may differ.
