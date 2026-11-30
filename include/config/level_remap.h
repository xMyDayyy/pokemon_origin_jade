#ifndef GUARD_CONFIG_LEVEL_REMAP_H
#define GUARD_CONFIG_LEVEL_REMAP_H

// =====================================================================
// Fixed levels (Balancing-Remake)
//
// Every wild and trainer Pokemon has a fixed level. Nothing depends on the
// player's party. Johto and Hoenn take the original game's level, scaled
// linearly per region at runtime:
//   Johto: HnS          3-56 -> 44-73 (above 56: 56-100 -> 73-100, post-game)
//   Hoenn: Emerald      3-58 -> 67-100 (above: 100)
// level = TO_LO + (level - FROM_LO) * (TO_HI - TO_LO) / (FROM_HI - FROM_LO),
// rounded, kept within 2..100.
// Kanto: the levels are written in the data (trainers_frlg.party: FireRed 5-63
// scaled to 5-47; wild_encounters.json as set by hand).
// Scripted encounters, gifts and roamers keep their script levels.
// TRUE replaces the anchor scaling of config/hoenn_scaling.h, johto_scaling.h
// and kanto_scaling.h (their corridors and bands are no longer used).
// =====================================================================

#define LEVEL_REMAP                  TRUE  // master switch

// Kanto's formula, used to write trainers_frlg.party (not applied at runtime).
#define REMAP_KANTO_FROM_LO          5
#define REMAP_KANTO_FROM_HI          63
#define REMAP_KANTO_TO_LO            5
#define REMAP_KANTO_TO_HI            47

#define REMAP_JOHTO_FROM_LO          3
#define REMAP_JOHTO_FROM_HI          56
#define REMAP_JOHTO_TO_LO            44
#define REMAP_JOHTO_TO_HI            73

#define REMAP_HOENN_FROM_LO          3
#define REMAP_HOENN_FROM_HI          58
#define REMAP_HOENN_TO_LO            67
#define REMAP_HOENN_TO_HI            100

// Johto entry from Kanto (Route 26, Route 27, Tohjo Falls): the HnS levels stay,
// but never below this.
#define REMAP_JOHTO_ENTRY_MIN        38

// =====================================================================
// Rematch level band (all regions)
//
// Every rematch follows the progress step P, so the player can always come back to
// rematches to level up. The team's highest fixed level (the ace) is clamped into a
// band around P, every other Pokemon keeps its distance to the ace (2..100).
// Phone rematches (trainerbattle_rematch) against normal gRematchTable trainers (not
// Wally, leaders, Elite Four, IsNormalPhoneRematchBattle):
//   ace = clamp(ace, P - REMATCH_BAND_BELOW, P - REMATCH_BAND_ABOVE).
//   With 3 and 0 the player's ace is at most 3 levels above the foe, so the soft
//   experience rule (REMAP_EXP_SOFT_ABOVE) does not cut the experience.
// Gym leader rematches of all regions (IsLeaderRematchBattle: HnS Kanto leaders incl.
// Janine's and Blue's first battle, Johto _2 and POSTOBC teams, Hoenn tiers Roxanne 2
// to Juan 5):
//   ace = clamp(ace, P + LEADER_REMATCH_BAND_LOW, P + LEADER_REMATCH_BAND_HIGH).
// Elite Four and champion rematches (GetLeagueRematchRoom) step up from room to room,
// the ace is set to a fixed level per room:
//   ace = P + LEAGUE_ROOM_1_OFFSET .. LEAGUE_ROOM_4_OFFSET, champion P + LEAGUE_CHAMPION_OFFSET.
//   Kanto after the Kanto title: Lorelei, Bruno, Agatha, Lance _2, champion Blue.
//   Johto after the Johto title: Will, Koga, Bruno, Karen, Lance (_2 and POSTOBC).
//   Hoenn after the Hoenn title: Sidney, Phoebe, Glacia, Drake, Wallace _2.
// Red is not part of any band (fixed levels).
// Which team comes still depends on the badges and titles, only the levels follow P.
// P = level of a normal player's strongest Pokemon at the progress step. The step
// only moves forward: Kanto badges 0-8, Kanto title, Johto badges 0-8, Johto title,
// Hoenn badges 0-8, Hoenn title (30 steps). A title step and the next region's
// 0 badges have the same level.
// =====================================================================

#define REMATCH_LEVEL_BAND           TRUE  // FALSE: rematches keep their fixed levels
#define REMATCH_BAND_BELOW           3     // phone rematch ace at least P - 3
#define REMATCH_BAND_ABOVE           0     // phone rematch ace at most P
#define LEADER_REMATCH_BAND_LOW      1     // gym leader rematch ace at least P + 1
#define LEADER_REMATCH_BAND_HIGH     4     // gym leader rematch ace at most P + 4
#define LEAGUE_ROOM_1_OFFSET         (-4)  // first Elite Four member: ace at P - 4
#define LEAGUE_ROOM_2_OFFSET         (-2)  // second: P - 2
#define LEAGUE_ROOM_3_OFFSET         0     // third: P
#define LEAGUE_ROOM_4_OFFSET         2     // fourth: P + 2
#define LEAGUE_CHAMPION_OFFSET       4     // champion: P + 4
#define REMATCH_BAND_PLAYER_LEVELS            \
{                                             \
    /* Kanto 0-8 badges, title */             \
     5, 13, 20, 22, 25, 30, 34, 35, 37, 43,   \
    /* Johto 0-8 badges, title */             \
    43, 50, 52, 55, 57, 59, 59, 62, 65, 70,   \
    /* Hoenn 0-8 badges, title */             \
    70, 72, 74, 79, 82, 83, 87, 91, 93, 96,   \
}

// =====================================================================
// Experience (replaces EXP_DAMP_* of config/hoenn_scaling.h while LEVEL_REMAP is TRUE)
// =====================================================================
// Base factor by region (where the battle takes place), in percent.
#define REMAP_EXP_KANTO_LOW_UNTIL    20    // Kanto, receiving Pokemon up to this level:
#define REMAP_EXP_KANTO_LOW_PERCENT  100
#define REMAP_EXP_KANTO_PERCENT      85    // Kanto above it (0.9.2: was 71)
#define REMAP_EXP_JOHTO_PERCENT      22
#define REMAP_EXP_HOENN_PERCENT      35    // also for maps outside the three regions

// Soft limit per receiving Pokemon, measured against the defeated or caught Pokemon.
// Only the receiver's own level counts: a high level lead does not change the
// experience of the Exp. Share members or of the second participant.
// more than ABOVE levels higher -> only ABOVE_PERCENT of the experience,
// more than BELOW levels lower -> no damping (from Kanto's third badge on).
#define REMAP_EXP_SOFT_ABOVE         4
#define REMAP_EXP_SOFT_ABOVE_PERCENT 25
#define REMAP_EXP_SOFT_BELOW         6

// EXP system in the challenge menu (ChallengeSettings.tx_Challenges_ExpSystem):
//   JADE   (0, default): region factors and soft limits above.
//   HYBRID (1): Kanto without its factor (100 percent at every level), Johto and
//               Hoenn keep their region factors. The over level rule per receiver
//               only above HYBRID_ABOVE levels and then HYBRID_ABOVE_PERCENT,
//               catch up rule as Jade.
//   NORMAL (2): no Origin Jade factor at all, only the expansion's scaled experience.
// The EXP. MULTIPLIER option multiplies on top in every system.
#define REMAP_EXP_HYBRID_ABOVE         6
#define REMAP_EXP_HYBRID_ABOVE_PERCENT 50

#endif // GUARD_CONFIG_LEVEL_REMAP_H
