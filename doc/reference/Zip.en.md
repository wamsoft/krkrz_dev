# Zip

ZIP compression class

## Members

### Constructors

- [Zip](#zip)

### Methods

- [open](#open)
- [add](#add)
- [close](#close)

### Constants

- [CompressionMethodStore](#compressionmethodstore)
- [CompressionMethodDeflate](#compressionmethoddeflate)
- [CompressionMethodBzip2](#compressionmethodbzip2)
- [CompressionMethodLzma](#compressionmethodlzma)

---

### Zip

Constructor

**Description**

Constructor

---

### open

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `filename` | `&nbsp;` | File name. |
| `overwrite` | `0` | 0: create normally, 1: overwrite, 2: append. |

**Description**

Opens a ZIP archive for writing

---

### add

Method

**Arguments**

| Arguments | Default | Description |
| --- | --- | --- |
| `srcfile` | `&nbsp;` | File to add (Kirikiri storage name). |
| `destfile` | `&nbsp;` | Name in the archive (path within the archive). |
| `compressLevel` | `void` | Compression level, from 0 (no compression) to 9 (maximum compression). Defaults to 6. |
| `password` | `void` | Encryption password. |
| `compressionMethod` | `Zip.CompressionMethodDeflate` | Compression method (CompressionMethodXXX). If the compression level is 0, the file is stored without compression. |
| `clearDate` | `false` | Leaves the date empty. By default, the file's date is stored. |

**Return value**

true if the file was added.

**Description**

Adds a file to the archive

---

### close

Method

**Description**

Closes the ZIP archive

---

### CompressionMethodStore

Constant

Value: `0`

**Description**

No compression

---

### CompressionMethodDeflate

Constant

Value: `8`

**Description**

DEFLATE compression (the default of add)

---

### CompressionMethodBzip2

Constant

Value: `12`

**Description**

BZIP2 compression

---

### CompressionMethodLzma

Constant

Value: `14`

**Description**

LZMA compression

---
