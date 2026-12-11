#pragma once

// The native parser mutates the input line terminator and tracks the remaining
// byte count. Callers supply accessible terminator storage and destination space.
char *__stdcall SkipTitleMusicCommentLine(char *cursor, int *remaining);
char *__stdcall ReadTitleMusicCommentLine(char *cursor, int *remaining, char *destination);
