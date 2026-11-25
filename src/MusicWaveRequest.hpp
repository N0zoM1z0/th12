#pragma once

// TH12 0x004300D0: copy a music path, select its .wav variant, enqueue opcode 1.
int __stdcall QueueMusicWaveRequest(int selection, const char *filename);
