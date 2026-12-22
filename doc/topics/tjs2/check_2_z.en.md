---
source_hash: 597b40f21a40
---

# Telling Kirikiri 2 and Kirikiri Z Apart
## Static detection
In the TJS2 preprocessor, `kirikiriz` is 1, so you can use it for anything that needs to switch statically.  
However, scripts compiled to bytecode cannot switch this way, because the bytecode is generated according to the preprocessor at compile time.
Scripts stored as text have no such problem.

## Dynamic detection
The System.versionInformation property reads "吉里吉里[きりきり] 2 実行コア…" in Kirikiri 2 but "吉里吉里[きりきり] Z 実行コア…" in Kirikiri Z, so you can tell them apart.  
System.versionString returns the engine version (e.g. 2.7.0.0). Its range overlaps with Kirikiri 2, so do not use it to tell them apart.
