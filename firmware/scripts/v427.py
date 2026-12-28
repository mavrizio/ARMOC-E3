"""Creality V4.2.7: check the vector table and create the .bin for the microSD."""
import shutil
import struct
import sys
from datetime import datetime
from pathlib import Path

Import("env")

APP_START = 0x08007000
FLASH_END = 0x0807F800  # The bootloader keeps its data in the last 2 KB.
RAM_START, RAM_END = 0x20000000, 0x20010000


def check_and_export(source, target, env):
    binary = Path(env.subst("$BUILD_DIR")) / (env.subst("$PROGNAME") + ".bin")
    data = binary.read_bytes()
    stack, reset = struct.unpack("<II", data[:8])
    print(f"Stack iniziale 0x{stack:08X}, reset vector 0x{reset:08X}, {len(data)} byte")
    if not (RAM_START < stack <= RAM_END and APP_START < reset < FLASH_END
            and APP_START + len(data) <= FLASH_END):
        sys.stderr.write("ERRORE: binario non adatto al bootloader da 28 KB\n")
        return 1
    if env.subst("$PIOENV") == "creality_v427":
        dist = Path(env.subst("$PROJECT_DIR")) / "dist"
        dist.mkdir(exist_ok=True)
        copy = dist / f"armoc-v427-{datetime.now():%Y%m%d-%H%M}.bin"
        shutil.copyfile(binary, copy)
        print(f"File per la microSD: {copy}")
    return 0


# Run even when nothing changed: every upload needs a new file name.
env.AlwaysBuild(env.Alias("buildprog"))
env.AddPostAction("buildprog", check_and_export)
