#pragma once

#include <switch.h>

/// The name a title gives itself in its control.nacp, English when it has one,
/// as the console's own menu would show it. Read through ncm and fs, one
/// 0x300-byte language entry at a time, so it needs no heap. Each title is
/// read once per run; false when the title has no control content on any
/// storage or no usable name in it.
///
/// What a person installed can name itself anything, so this is a hint for the
/// server to show whoever identifies the game, never the game's identity.
bool getTitleName(u64 titleId, char* out, size_t outSize);

/// A fixed-size nacp field that holds a real string: it ends inside the field,
/// carries no control bytes and is valid UTF-8.
bool isPlausibleTitleName(const char* field, size_t fieldSize);
