"""Export only Aurora pipeline descriptors for an optional local app seed."""
import argparse
import os
from pathlib import Path
import sqlite3
import tempfile


def export(source: Path, destination: Path) -> int:
    if source.resolve() == destination.resolve():
        raise ValueError("the seed must be separate from the live cache")
    # Read a consistent snapshot including committed WAL pages. Do not copy
    # Dawn binaries, unrelated tables or deleted pages into the package.
    with tempfile.TemporaryDirectory(dir=destination.parent) as tmp:
        seed = Path(tmp) / "seed.db"
        src = sqlite3.connect(source.resolve().as_uri() + "?mode=ro", uri=True)
        dst = sqlite3.connect(seed)
        try:
            src.execute("BEGIN")
            version, = src.execute("SELECT value FROM aurora_schema").fetchall()
            dst.execute("CREATE TABLE aurora_schema (value INTEGER NOT NULL)")
            dst.execute("INSERT INTO aurora_schema VALUES (?)", version)
            dst.execute("""CREATE TABLE pipeline_cache (
                type INTEGER NOT NULL, hash INTEGER NOT NULL, config_version INTEGER NOT NULL,
                config_size INTEGER NOT NULL, config BLOB NOT NULL, first_frame_used INTEGER NOT NULL,
                PRIMARY KEY (type, hash))""")
            rows = src.execute("""SELECT type, hash, config_version, config_size, config, first_frame_used
                                  FROM pipeline_cache WHERE typeof(config)='blob' AND length(config)=config_size
                                  ORDER BY first_frame_used""")
            count = dst.executemany("INSERT INTO pipeline_cache VALUES (?,?,?,?,?,?)", rows).rowcount
            if count <= 0:
                raise ValueError("no pipeline descriptors in source cache")
            dst.commit()
        finally:
            dst.close()
            src.close()
        os.replace(seed, destination)
        return count


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path)
    args = parser.parse_args()
    try:
        print(f"Bundled {export(args.source, args.destination)} pipeline descriptors")
    except (OSError, sqlite3.Error, ValueError) as error:
        parser.error(str(error))
