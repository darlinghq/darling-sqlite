# darling-sqlite

[SQLite](https://www.sqlite.org) for [Darling](https://github.com/darlinghq/darling). It builds `/usr/lib/libsqlite3.dylib` and the `sqlite3` command.

The sources are SQLite's amalgamation, version 3.32.3 (`sqlite3.c`, `shell.c` and the headers). `apple_exec_b.c` adds `sqlite3_exec_b`, which macOS has and SQLite doesn't. The compile options for Darling are in `CMakeLists.txt`.

## Building

This repository is built as part of Darling, where it's the `src/external/sqlite` submodule. See the [build instructions](https://docs.darlinghq.org/build-instructions.html).

## Contributing

See [Contributing](https://docs.darlinghq.org/contributing/index.html) for how to submit a pull request.
