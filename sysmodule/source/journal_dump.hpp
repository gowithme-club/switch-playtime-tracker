#pragma once

// Writes Horizon's whole play journal to sdmc:/config/gowithme.club/journal.tsv,
// one raw entry per line, nothing interpreted: the three clocks as the journal
// holds them, the program or user id, the event type. It is how a console's
// history is read off the console when NX Activity Log's export cannot be had
// (it crashes on some consoles) and how the placement of old entries is checked.
//
// Armed by sdmc:/config/gowithme.club/dump-journal.txt, which is deleted before
// the dump starts, so a dump that goes wrong does not repeat on its own. Runs
// on the main loop, after psc is registered: a few thousand pdm reads, seconds
// of work, during which the module can still be switched off.
void dumpJournalIfAsked();
