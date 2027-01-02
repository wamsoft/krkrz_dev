---
source_hash: 3d0166b81e2b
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
