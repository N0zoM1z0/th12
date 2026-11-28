// Release-build trace hooks. Each canonical entry is a separate RET-only owner
// still called with its format and arguments; no output is produced.

// "SnapShot! %s" and "scene %d -> %d" callers at 0042FCA0/004311E0.
void __cdecl TraceRuntimeScene(const char *, ...) {}

// Sound queue and prepared-music callers ("Streming BGM Reopen %d").
void __cdecl TraceSoundQueue(const char *, ...) {}

// Music decoder open/configure callers ("Streaming File Open %s").
void __cdecl TraceMusicStream(const char *, ...) {}
