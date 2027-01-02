# Debug

The Debug class provides debugging features for Kirikiri. You cannot create objects of this class.

Kirikiri's console log is named krkr.console.log. The file created when the engine terminates abnormally is named krkr.crash.log.

By default these log files are written to the data folder (the -datapath command-line option). They are not written if the directory cannot be written to. krkr.crash.log is created only on Windows / Linux / macOS.

You can change where krkr.console.log is written with the logLocation property.

## Members

### Properties

- [logLocation](#loglocation)
- [logToFileOnError](#logtofileonerror)
- [clearLogFileOnError](#clearlogfileonerror)

### Methods

- [message](#message)
- [notice](#notice)
- [log](#log)
- [startLogToFile](#startlogtofile)
- [logAsError](#logaserror)
- [addLoggingHandler](#addlogginghandler)
- [removeLoggingHandler](#removelogginghandler)
- [getLastLog](#getlastlog)
- [prettyPrint](#prettyprint)

---

### logLocation

Property \ Access: `r/w`

**Description**

Log file location

Represents the directory log files are written to. This property can also be written.

By default it is set to the data folder (the -datapath command-line option).

After you change this value, subsequent logs are written as krkr.console.log under that directory.

---

### logToFileOnError

Property \ Access: `r/w`

**Description**

Whether to write the console log to a file when an error occurs

If true, writing the console log to a file starts when an error
occurs.

If false, writing the log to a file does not start even when an error occurs.

**See also:** [Debug.startLogToFile](Debug.md#startlogtofile) / [Debug.clearLogFileOnError](Debug.md#clearlogfileonerror)

---

### clearLogFileOnError

Property \ Access: `r/w`

**Description**

Whether to clear the console log file when an error occurs

If true, the console log is cleared automatically when an error occurs.

If false, it is not cleared and the log is appended to the existing log file.

**See also:** [Debug.startLogToFile](Debug.md#startlogtofile) / [Debug.logToFileOnError](Debug.md#logtofileonerror)

---

### message

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `message` | `&nbsp;` | Message to write. |

**Description**

Writes a message to the console

Writes a message to the **console**.

---

### notice

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `message` | `&nbsp;` | Message to write. |

**Description**

Writes an important message to the console

Writes a message to the **console**.

Unlike [Debug.message](Debug.md#message), messages written here are always written to the log file, even if writing to the log file
starts partway through (messages written with Debug.message are written only back to a certain point).
Use it for important information that will be useful when log files are collected.

---

### log

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `text` | `&nbsp;` | Specify the text to output. |
| `level` | `"info"` | Specify the severity as one of "verbose", "debug", "info", "warn", "error", or "critical", or as the corresponding number from 0 to 5. Case is ignored. Any other value throws an exception. |
| `source` | `""` | Specify the source ( e.g. "game" ). |
| `category` | `""` | Specify the category ( e.g. "image" ). |
| `location` | `""` | Specify the location ( e.g. "main.tjs:12" ). |

**Description**

Outputs a log line with a severity and source

Outputs one log line with a severity and labels for its source, category, and location.

If you pass source, the line takes the form `[source:category] location: text`. It arrives in this form at the console, the log file, and the handlers of [Debug.addLoggingHandler](Debug.md#addlogginghandler). In the browser REPL ( -replweb ), you can filter by each label.

Scripts are free to decide what to put in source, category, and location. When the -loglevel command-line option is given, these lines are filtered like any other log. Without it, they are recorded regardless of severity.

Older versions of Kirikiri Z do not have this method. In scripts that must run on both, check `typeof Debug.log != "undefined"` before calling it.

---

### startLogToFile

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `clear` | `false` | If true, the log file is cleared.<br>If false, the log is appended to the existing file. |

**Description**

Starts writing the console log to a file

Starts writing the console log to a file.

**See also:** [Debug.logToFileOnError](Debug.md#logtofileonerror) / [Debug.clearLogFileOnError](Debug.md#clearlogfileonerror)

---

### logAsError

Method

**Description**

Starts writing the log to a file as if an error had occurred

Makes Kirikiri handle the error log file the same way it does when an error occurs.
That is, if
[Debug.logToFileOnError](Debug.md#logtofileonerror) is true, it starts writing the console log
to a file, and if [Debug.clearLogFileOnError](Debug.md#clearlogfileonerror) is true, it clears
the file first.

In contrast, [Debug.startLogToFile](Debug.md#startlogtofile) unconditionally starts writing the console log
to a file.

**See also:** [Debug.startLogToFile](Debug.md#startlogtofile) / [Debug.logToFileOnError](Debug.md#logtofileonerror) / [Debug.clearLogFileOnError](Debug.md#clearlogfileonerror)

---

### addLoggingHandler

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `handler` | `&nbsp;` | Logging handler. |

**Description**

Adds a logging handler

Registers a handler that is called each time an error log entry is written.

The handler is called with the log message as its argument.

Logging from within the registered method does not cause a recursive call; it is ignored.

---

### removeLoggingHandler

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `handler` | `&nbsp;` | Logging handler. |

**Description**

Removes a logging handler

Removes a registered logging handler.

---

### getLastLog

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `lines` | `void` | Number of lines to get. If omitted, up to the maximum number of<br>lines held is returned. |

**Description**

Gets log lines not yet written

Gets log lines that have not been written out yet.

---

### prettyPrint

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `value` | `&nbsp;` | Value to format. |
| `depth` | `2` | Depth of recursive expansion. Default is 2. |
| `compact` | `false` | If true, produces compact single-line output. Default is false. |

**Return value**

The formatted string.

**Description**

Pretty-prints a value

Formats any TJS value, including the contents of dictionaries, arrays and objects, into a readable string
and returns it. Intended for debugging in the REPL and in log output.

---
