#ifndef GUARD_CONSTANTS_BOSS_REMATCH_OJ_H
#define GUARD_CONSTANTS_BOSS_REMATCH_OJ_H

// The three final bosses after the Hoenn title. Scripts pass the id in VAR_0x8004.
// Each id owns a 4-bit counter in VAR_BOSS_REMATCH (src/boss_rematch_oj.c); never
// renumber them.
#define BOSS_REMATCH_BLUE       0   // Viridian Gym, final battle
#define BOSS_REMATCH_SILVER     1   // Mt. Silver summit
#define BOSS_REMATCH_STEVEN     2   // Meteor Falls, Steven's cave
#define BOSS_REMATCH_COUNT      3

#endif // GUARD_CONSTANTS_BOSS_REMATCH_OJ_H
