---
source_hash: 7f33882215a3
---

# Logging

Kirikiri Z records a runtime log and writes it to the console and/or a file as specified.
It appears on the console only when you launch with `-consolelog` or `-repl`.
The output level and format can be controlled in several ways.

For the detailed specification and design, see the guide in src/core:

- [doc/Logging.md](https://github.com/wamsoft/krkrz/blob/master/doc/Logging.md)

---

## Log levels

Kirikiri Z has the following six log levels (higher in the list means more important).

- `critical` — problems that prevent the program from continuing
- `error` — errors
- `warning` — warnings ( `Debug.notice` / `TVPAddImportantLog` )
- `info` — normal log ( `Debug.message` / `TVPAddLog` )
- `debug` — debug information
- `verbose` — even finer detail ( not included in default builds )

The build-time defaults are:

| Build | Default level |
|---|---|
| `MASTER` ( desktop ) | `info` ( without the engine's detailed log ) |
| `MASTER` ( mobile ) | `warning` |
| Release ( non-MASTER ) | `info` |
| Debug | `debug` |

To override it at run time, use the command-line option
[`-loglevel=<level>`](../../guide/CommandLine.md).
This is handy for temporarily collecting a detailed log from a distributed binary other than `MASTER`.

```
krkrz64 -loglevel=debug -consolelog=debug data/
```

`-loglevel` is the severity at the source and applies to every destination; lines below it are not
written to the log file either. To see the log on
the console, also specify `-consolelog`, as in the example above.

Progress details from the engine and plugins are at the `debug` level. If the default log does not show
what you are looking for, launch with `-loglevel=debug` as in the example above. If there are too many
lines, `-consolelog=warn` limits only the console to warnings and errors; the log file keeps everything.

---

## Reading a line

```
12:33:25 [layerExImage] plugin linked
12:33:25 ! [win32ole] bad CLSID No.Such.Object
```

- A `!` after the time marks a line of `warning` severity or higher.
- `[name]` is the source of the line, such as a plugin. Some lines do not have it.
- Most plugins write one line, `[plugin name] plugin linked`, when they are loaded.
- Some lines, such as the engine's debug information, also show the source file name and line number.

Plugin logs use the same levels, and `-loglevel` and `-consolelog` apply to them as well. Older plugins
only use `info` and `warning`. To write logs from your own plugin, see
[doc/Logging.md](https://github.com/wamsoft/krkrz/blob/master/doc/Logging.md).

---

## Related options

| Option | Function |
|---|---|
| `-loglevel=<level>` | Set the log level at run time |
| `-consolelog=<off\|error\|warn\|info\|debug\|all>` | Lowest severity written to the console ( default: none; `info` with `-repl` ) |
| `-debug=yes` | Debug mode ( enables debugging aids ) |
| `-forcelog=yes` | Always write the console log to a file |
| `-logerror=yes` | Write the log to a file on error |
| `-memstatinterval=N` | Periodic memory statistics log |
| `-memstatonexit=1` | Statistics log on exit |
| `-cachelistonexit=<mode>` | Cache list log on exit |
