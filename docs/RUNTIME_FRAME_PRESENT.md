# Runtime frame presentation and pacing

The complete reviewed owners450810/156,450580/119,450720/226 and
4501E0/525 are supplied in RuntimeFramePresent.cpp. The existing timing
owner is projected at40h (start),60h (last present),68h (last raster),
74h (requested sleep),78h (profile index), and7Ch (12-byte sleep
profiles: maximum/current/streak). The nominal type and full allocation
remain unproved. No independent runtime storage is defined.

Preparation flushes the actual four-slot animation back-buffer queue.
Pressed bit40000h requests the original screenshot path: make snapshot
directory, scan the first available th000.bmp through th999.bmp with
the actual FileExists, and invoke actual CaptureRuntimeSnapshot when
an index is available. Native limit1000 and the single filename buffer
are retained.

All three present owners call that actual preparation, then the D3D9
Present method. A negative HRESULT releases runtime surfaces and
render targets, resets with the real stored parameters, recreates
targets, captures surfaces and initializes device state before setting
runtime reset-state574h to2. They call the actual pause-record FPS and
distortion timing owners when their singletons exist. The ordinary
variant has no additional pacing. The paced variant captures the
clock, optionally sleeps for positive remaining60Hz time less3.5ms
in mode1, records lastRaster before present and lastPresent afterward
before the conditional timing calls.

Adaptive presentation computes the requested60Hz sleep less2.5ms,
updates the selected profile with its15-sample increase threshold,
maximum and nonnegative clamp. If the last raster sample is in the
future reset it; otherwise the1/59s threshold selects wait/raster
polling or a positive current sleep decrement. In the wait arm sleep
in1ms increments until13ms elapsed, then poll the actual GetRasterStatus
while success, nonzero nondecreasing scanline and not in vblank. Capture
lastRaster, present/recover, sample both timing services, retain the
extra clock call, sleep the positive selected profile value and capture
lastPresent. No invented guard or retry cap is introduced.

| Owner | Native/cold bytes | Comparison |
| --- | ---: | --- |
| PrepareRuntimePresent | 156/156 | 11 fields, six stack displacement differences |
| PresentRuntimeFrame | 119/119 | Exact, 15 fields |
| PresentRuntimeFramePaced | 226/226 | Exact, 24 fields |
| PresentRuntimeFrameAdaptive | 525/501 | 32/32 role-bound fields,493 shifted positions differ |

The actual snapshot, copy queue, file I/O, clock, surface recovery,
state initialization and both timing providers participate in the
selected cold graph. The two exact owners pass complete extent and
all decoded linked fields. Preparation has only buffer/cookie stack
placement differences; adaptive has distinct compiler local/register
and branch scheduling. These two remain frontiers. No live D3D, full
game or original runtime claim; unresolved deeper diagnostic anchors
are not runnable code. No assembly or artificial padding added.


The follow-up filename declaration-scope trial preserved156 bytes and
six stack displacement differences; the adaptive shared-reset expression
trial produced485/native525 bytes with506 shifted diagnostic differences
(previous493). Both were reverted; no source or exact credit was taken.
