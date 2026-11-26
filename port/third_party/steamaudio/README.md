# Steam Audio (headers only)

Valve's Steam Audio C API, licensed under the Apache License 2.0 (each
header's notice; the licence's text in `LICENSE.txt`).

Upstream: https://github.com/ValveSoftware/steam-audio, release `v4.8.1`,
`steamaudio_4.8.1.zip` (the release's SDK archive), SHA-256
`4a0aa5ec1176f38f0b0993a37c2259d9e86f27e22d5e24f83ec4c3cb9a1d5449`.

Only `include/phonon.h` (SHA-256
`cfab67684fe1ed75a16bb9bccb81c31276b6fb3bad904073407db900045229e7`) and
`include/phonon_version.h` (SHA-256
`ed3a14daa8a32c5884400ff12fe9acaee80b324279450f16083519cfc25270b1`) are
kept, unchanged.

Used by the Windows host's `audio.propagation = "steam"` prototype
(`port/windows/host/host_steam_audio.c`), which loads the SDK's prebuilt
`phonon.dll` at run time from the game's folder (`LoadLibrary`, nothing
linked). The DLL is not in the repository: it is the SDK's
`lib/windows-x64/phonon.dll`, which includes Intel IPP under Intel's own
binary licence (the SDK's `THIRDPARTY.md`). Without it the setting falls
back to "enhanced".
