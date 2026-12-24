#!/usr/bin/env python3
"""Makes assets/, src/christmas/assets.s and include/ld_symbols.h again, out of the christmas mod in hm64-mod-library.

    python3 tools/make_assets.py ../../hm64-mod-library

Only needed after changing a text, cutscene, map or sprite there. It needs what the library's recomp/build.py
needs: see recomp/README.md there. What the assets share with the game isn't in the files: the mod takes that
from the player's ROM when the game starts.
"""

import shutil
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    library = Path(sys.argv[1]).resolve()
    sys.path.insert(0, str(library / "recomp"))
    import build

    settings = build.load_settings()
    build.BUILD.mkdir(exist_ok=True)
    build.prepare_shared_files(settings)
    tools = [build.find_llvm_tool(settings, name) for name in ("clang", "ld.lld")]
    splitter = build.Splitter(build.path_setting(settings, "rom"))
    mod, = build.find_mods(["christmas"])
    build.build_mod(mod, splitter, *tools, build.find_mod_tool(settings))

    made = build.BUILD / "mods" / mod.name
    # the songs (.seq) aren't from the library
    for part in (HERE / "assets").glob("*.bin"):
        part.unlink()
    # not the folder whole/, where the game's parts are still in them
    for part in sorted((made / "assets").glob("*.bin")):
        shutil.copy2(part, HERE / "assets")

    assembly = (made / "assets.s").read_text().replace(f"build/mods/{mod.name}/assets/", "assets/")
    (HERE / "src" / "christmas" / "assets.s").write_text("# Made by tools/make_assets.py\n" + assembly)
    header = (made / "include" / "ld_symbols.h").read_text()
    (HERE / "include" / "ld_symbols.h").write_text("// Made by tools/make_assets.py\n" + header)


if __name__ == "__main__":
    main()
