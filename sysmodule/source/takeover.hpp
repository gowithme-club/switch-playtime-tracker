#pragma once

#include <switch.h>

// Holding R while a game starts makes Atmosphère load the homebrew menu in the
// game's place. The process keeps the game's title id, and the console's play
// journal records an ordinary launch of that game, so without a check the time
// spent in homebrew is credited to whatever game was picked to carry it.
//
// Atmosphère says which processes it replaced (pm:dmnt command 65000). The
// running title is asked once per process; a replaced one is not reported as
// playing, and the moment is written down so that the journal's record of the
// same launch can be recognised and left out when the closed sessions go up.

/// True when Atmosphère loaded the homebrew menu in place of the application
/// `pid`. `sincePollRaw` is the user clock at the previous look at the running
/// application, when that saw another process or none (0 when there was no
/// previous look): the launch happened between then and now.
bool isHomebrewTakeover(u64 pid, u64 titleId, u64 sincePollRaw);

/// True when the journal's launch of `titleId` at `launchRaw` (user clock, as
/// pdm stamps it), last seen at `endRaw`, is one that was found to be the
/// homebrew menu. Logs the first time each is left out.
bool isTakeoverLaunch(u64 titleId, u64 launchRaw, u64 endRaw);
