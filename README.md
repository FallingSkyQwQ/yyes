# yyes

A clean-room, dependency-free, single-file **C++20** reimplementation of GNU `yes` —
with the classic behavior intact and a questionable personality layer on top.

```console
$ yyes -m pirate -n 2
aye, y!
aye, y, yarr!
```

## Why?

Because `yes` clearly needed more feelings. Also:

- **Clean room**: written from the man page and observed behavior; no GNU source consulted.
- **Fast path**: a 1 MiB block is pre-filled with the record and blasted out with `write(2)`.
  No iostream, no per-line allocation, no formatting in the hot loop.
- **Portable**: Linux, macOS, Windows (MinGW and MSVC).
- **Zero dependencies**: one translation unit and CMake.

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

The binary lands in `build/yyes` (or `build/Release/yyes.exe` with multi-config generators).

## Usage

GNU-compatible basics:

```sh
yyes                              # y, forever
yyes hello                        # hello, forever
yyes are you sure                 # are you sure, forever
yyes | head -n 3                  # y y y
```

Practical extras:

```sh
yyes -n 5                         # stop after 5 lines
yyes -c 4096                      # stop after 4096 bytes
yyes -S '| ' -n 3                 # y| y| y|
yyes -z -n 2                      # NUL-terminated records
yyes -e 'tab\there' -n 1          # decode \t, \n, \0, \xHH, \NNN, \e
yyes --stats -n 1000000           # throughput summary on stderr
```

With feelings:

```sh
yyes -m excited -n 3              # y! / y!! / y!!!
yyes -m polite -n 2               # y, please. / y, thank you.
yyes -m sarcastic -n 2            # y, obviously. / y, sure, whatever.
yyes -m sleepy -n 3               # y... / y... (yawn) / y... zzz
yyes -m existential -n 2          # y, but does it even matter? / ...
yyes -m pirate -n 2               # aye, y! / aye, y, yarr!
yyes -m shy -n 2                  # y, um... / y... sorry.
yyes -m chaos --seed 42 -n 5      # reproducible nonsense
yyes --yell --stutter -n 1 yes    # Y-Y-YES!
yyes --rainbow -m sleepy -n 6     # consult your terminal
```

## Options

| Option | Description |
| --- | --- |
| `-n, --lines=N` | Output `N` complete lines, then stop. |
| `-c, --bytes=N` | Output at most `N` bytes, then stop. May cut a line. |
| `-S, --separator=STR` | Use `STR` instead of `\n` as the separator. |
| `-z, --zero-terminated` | Use NUL as the separator. |
| `-e, --escapes` | Interpret backslash escapes in `STRING` and the separator. |
| `--stats` | Print lines, bytes, elapsed time and throughput to stderr. |
| `-m, --mood=NAME` | `excited`, `polite`, `sarcastic`, `sleepy`, `existential`, `pirate`, `shy`, `chaos`. |
| `--yell` | Uppercase everything and add escalating exclamation marks. |
| `--stutter` | Turn `yes` into `y-y-yes`. |
| `--rainbow` | Wrap each line in cycling ANSI colors. |
| `--seed=N` | Seed the RNG used by `chaos` for reproducible output. |
| `-h, --help` | Show help and exit. |
| `-V, --version` | Show version and exit. |

## Behavior notes

- No operands prints `y`, exactly like GNU `yes`.
- Multiple operands are joined with a single space.
- Options stop at the first operand; use `--` before strings that start with `-`.
- `-n 0` and `-c 0` produce nothing.
- `-c` counts bytes and may end mid-record; `-n` always emits whole records.
- `-z` overrides `-S`. `-S` accepts an empty string.
- On POSIX, a closed pipe uses the default `SIGPIPE` behavior, so `yyes | head -n 1`
  terminates silently. If `SIGPIPE` is ignored by the parent, `yyes` reports
  `write error` and exits with status 1.
- On Windows, stdout is switched to binary mode so NUL separators and `\r` work.

## Clean-room statement

`yyes` is an independent implementation. It was written from the `yes(1)` man page,
POSIX/standard behavior and black-box observation. No GNU coreutils source code was
copied, read, or consulted while writing this project.

## License

MIT. See [LICENSE](LICENSE).
