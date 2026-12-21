#pragma once

#include <vector>

#include "ingest.hpp"

/// Adds what a batch stored last to the installer's list (RECENT_FILE). Built
/// into the installer too, which sends batches of its own.
void writeRecentSessions(const std::vector<IngestStoredSession>& latest);
