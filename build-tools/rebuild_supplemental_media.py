from argparse import ArgumentParser
from pathlib import Path, PurePosixPath
from zipfile import ZipFile


def is_menu_source(name):
    path = PurePosixPath(name.replace(chr(92), "/").lower())
    return (path.parts and path.parts[0] == "ui"
            and (path.suffix in {".menu", ".h"} or path.name == "menus.txt"))


def rebuild_media(source, target):
    if source.resolve() == target.resolve():
        raise ValueError("Use a separate output PK3")
    with ZipFile(source) as incoming, ZipFile(target, "x") as outgoing:
        for entry in incoming.infolist():
            if not entry.is_dir() and not is_menu_source(entry.filename):
                outgoing.writestr(entry, incoming.read(entry))
    with ZipFile(target) as rebuilt:
        if rebuilt.testzip() is not None:
            raise ValueError("Rebuilt media archive failed its CRC check")
        if any(is_menu_source(name) for name in rebuilt.namelist()):
            raise ValueError("Rebuilt media archive contains menu source")


if __name__ == "__main__":
    parser = ArgumentParser(description="Build a supplemental PK3 containing media without menu overrides.")
    parser.add_argument("source", type=Path)
    parser.add_argument("target", type=Path)
    args = parser.parse_args()
    rebuild_media(args.source, args.target)
