#include "global.h"
#include "level_scaling.h"
#include "battle.h"
#include "data.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "wild_encounter.h"
#include "event_data.h"
#include "battle_setup.h"
#include "caps.h"
#include "hoenn_badges.h"
#include "johto_badges.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"
#include "constants/trainers.h"
#include "config/hoenn_scaling.h"
#include "config/johto_scaling.h"
#include "config/kanto_scaling.h"
#include "config/level_remap.h"

// =====================================================================
// Level scaling, rules in config/hoenn_scaling.h, config/johto_scaling.h
// and config/kanto_scaling.h.
// Hoenn: every mapsec where IsHoennMapsec is TRUE, unlisted ones use the
// default corridor. Johto: only the mapsecs in its corridor table.
// Kanto: FRLG maps (IsFrlgKantoMap), only after the Kanto title.
// After a region's title its corridors lose their ceiling.
// =====================================================================

#if defined(POKEMON_HNS)

bool32 IsHoennMapsec(u32 mapSecId)
{
    if (mapSecId >= MAPSEC_LITTLEROOT_TOWN && mapSecId < MAPSEC_NONE)
        return TRUE;
    // Hoenn mapsecs inside the Johto/Kanto number range
    if (mapSecId == MAPSEC_VICTORY_ROAD
     || mapSecId == MAPSEC_SAFARI_ZONE
     || mapSecId == MAPSEC_ABANDONED_SHIP
     || mapSecId == MAPSEC_LILYCOVE_CITY)
        return TRUE;
    return FALSE;
}

#else

bool32 IsHoennMapsec(u32 mapSecId)
{
    return FALSE;
}

#endif

#if defined(POKEMON_HNS) && (HOENN_LEVEL_SCALING == TRUE || JOHTO_LEVEL_SCALING == TRUE || KANTO_LEVEL_SCALING == TRUE)

struct ScalingCorridor
{
    u16 mapsec;
    u8 floor;
    u8 ceiling;
    // Optional: storyCeiling replaces ceiling while var storyVar is below storyValue.
    u8 storyCeiling;
    u16 storyVar;
    u16 storyValue;
};

// A map whose trainers have their own band top and corridor (Johto league rooms).
struct ScalingRoom
{
    u16 map;
    s8 extra;
    u8 floor;
    u8 ceiling;
};

struct ScalingRules
{
    const struct ScalingCorridor *corridors;
    u16 corridorCount;
    const struct ScalingRoom *rooms;
    u16 roomCount;
    u8 trainerBelow;
    u8 trainerAbove;
    u8 wildBelow;
    u8 wildAbove;
    u8 bossExtra;
    u8 fixedMinLevel;
    u8 evoOtherLevel;
    u8 evoSkipPercent;
    // Skips only while the scaled level is below the lowest evolution level + this (0: always).
    u8 evoSkipMaxOver;
    u8 minLevel;
    u8 maxLevel;
    u8 defaultFloor;
    u8 defaultCeiling;
    bool8 trainerEvolve;
    // TRUE: only mapsecs in the corridor table scale (Johto).
    // FALSE: IsHoennMapsec / IsFrlgKantoMap decide, unlisted mapsecs use the defaults.
    bool8 corridorListIsRegion;
    // TRUE: never below the level from the party/encounter data (Kanto).
    bool8 originalLevelIsFloor;
    // TRUE: static and scripted encounters and roamers are at least the top of
    // the wild band (ScaleStaticMonLevel; Johto, Hoenn).
    bool8 staticFloor;
    // Once this title flag is set, titleCeiling replaces every ceiling.
    u16 titleFlag;
    u8 titleCeiling;
};

#if HOENN_LEVEL_SCALING == TRUE
static const struct ScalingCorridor sHoennCorridors[] =
{
    HOENN_SCALING_CORRIDORS
};

static const struct ScalingRules sHoennRules =
{
    .corridors           = sHoennCorridors,
    .corridorCount       = ARRAY_COUNT(sHoennCorridors),
    .trainerBelow        = HOENN_SCALING_TRAINER_BELOW,
    .trainerAbove        = HOENN_SCALING_TRAINER_ABOVE,
    .wildBelow           = HOENN_SCALING_WILD_BELOW,
    .wildAbove           = HOENN_SCALING_WILD_ABOVE,
    .bossExtra           = HOENN_SCALING_BOSS_EXTRA,
    .fixedMinLevel       = HOENN_SCALING_FIXED_MIN_LEVEL,
    .evoOtherLevel       = HOENN_SCALING_EVO_OTHER_LEVEL,
    .evoSkipPercent      = HOENN_SCALING_EVO_SKIP_PERCENT,
    .evoSkipMaxOver      = HOENN_SCALING_EVO_SKIP_MAX_OVER,
    .minLevel            = HOENN_SCALING_MIN_LEVEL,
    .maxLevel            = HOENN_SCALING_MAX_LEVEL,
    .defaultFloor        = HOENN_SCALING_DEFAULT_FLOOR,
    .defaultCeiling      = HOENN_SCALING_DEFAULT_CEILING,
    .trainerEvolve       = HOENN_SCALING_TRAINER_EVOLVE,
    .corridorListIsRegion = FALSE,
    .originalLevelIsFloor = FALSE,
    .staticFloor         = TRUE,
    .titleFlag           = FLAG_IS_HOENN_CHAMPION,
    .titleCeiling        = HOENN_SCALING_TITLE_CEILING,
};
#endif

#if JOHTO_LEVEL_SCALING == TRUE
static const struct ScalingCorridor sJohtoCorridors[] =
{
    JOHTO_SCALING_CORRIDORS
};

static const struct ScalingRoom sJohtoRooms[] =
{
    JOHTO_SCALING_ROOMS
};

static const struct ScalingRules sJohtoRules =
{
    .corridors           = sJohtoCorridors,
    .corridorCount       = ARRAY_COUNT(sJohtoCorridors),
    .rooms               = sJohtoRooms,
    .roomCount           = ARRAY_COUNT(sJohtoRooms),
    .trainerBelow        = JOHTO_SCALING_TRAINER_BELOW,
    .trainerAbove        = JOHTO_SCALING_TRAINER_ABOVE,
    .wildBelow           = JOHTO_SCALING_WILD_BELOW,
    .wildAbove           = JOHTO_SCALING_WILD_ABOVE,
    .bossExtra           = JOHTO_SCALING_BOSS_EXTRA,
    .fixedMinLevel       = JOHTO_SCALING_FIXED_MIN_LEVEL,
    .evoOtherLevel       = JOHTO_SCALING_EVO_OTHER_LEVEL,
    .evoSkipPercent      = JOHTO_SCALING_EVO_SKIP_PERCENT,
    .minLevel            = JOHTO_SCALING_MIN_LEVEL,
    .maxLevel            = JOHTO_SCALING_MAX_LEVEL,
    .defaultFloor        = JOHTO_SCALING_DEFAULT_FLOOR,
    .defaultCeiling      = JOHTO_SCALING_DEFAULT_CEILING,
    .trainerEvolve       = JOHTO_SCALING_TRAINER_EVOLVE,
    .corridorListIsRegion = TRUE,
    .originalLevelIsFloor = FALSE,
    .staticFloor         = TRUE,
    .titleFlag           = FLAG_IS_JOHTO_CHAMPION,
    .titleCeiling        = JOHTO_SCALING_TITLE_CEILING,
};
#endif

#if KANTO_LEVEL_SCALING == TRUE
// No corridors: from the hand-set level up to the absolute maximum.
static const struct ScalingRules sKantoRules =
{
    .corridors           = NULL,
    .corridorCount       = 0,
    .trainerBelow        = KANTO_SCALING_TRAINER_BELOW,
    .trainerAbove        = KANTO_SCALING_TRAINER_ABOVE,
    .wildBelow           = KANTO_SCALING_WILD_BELOW,
    .wildAbove           = KANTO_SCALING_WILD_ABOVE,
    .bossExtra           = KANTO_SCALING_BOSS_EXTRA,
    .fixedMinLevel       = KANTO_SCALING_FIXED_MIN_LEVEL,
    .evoOtherLevel       = KANTO_SCALING_EVO_OTHER_LEVEL,
    .evoSkipPercent      = KANTO_SCALING_EVO_SKIP_PERCENT,
    .minLevel            = KANTO_SCALING_MIN_LEVEL,
    .maxLevel            = KANTO_SCALING_MAX_LEVEL,
    .defaultFloor        = KANTO_SCALING_MIN_LEVEL,
    .defaultCeiling      = KANTO_SCALING_MAX_LEVEL,
    .trainerEvolve       = KANTO_SCALING_TRAINER_EVOLVE,
    .corridorListIsRegion = FALSE,
    .originalLevelIsFloor = TRUE,
    .staticFloor         = FALSE,
    .titleFlag           = FLAG_IS_KANTO_CHAMPION,
    .titleCeiling        = KANTO_SCALING_MAX_LEVEL,
};
#endif

// FRLG Kanto map: a Kanto mapsec outside HnS's map groups, which come first in
// data/maps/map_groups.json (before Emerald's, MAP_LITTLEROOT_TOWN). Johto's league
// maps (Kanto mapsec) keep the Johto rules.
static bool32 IsFrlgKantoMap(void)
{
    u32 mapsec = gMapHeader.regionMapSectionId;

    if (mapsec < KANTO_MAPSEC_START || mapsec > KANTO_MAPSEC_END)
        return FALSE;
    return gSaveBlock1Ptr->location.mapGroup >= MAP_GROUP(MAP_LITTLEROOT_TOWN);
}

// Leaves floor/ceiling untouched if the mapsec has no corridor.
static bool32 FindCorridor(const struct ScalingRules *rules, u16 mapsec, u8 *floor, u8 *ceiling)
{
    u32 i;

    for (i = 0; i < rules->corridorCount; i++)
    {
        if (rules->corridors[i].mapsec == mapsec)
        {
            if (floor != NULL)
                *floor = rules->corridors[i].floor;
            if (ceiling != NULL)
            {
                *ceiling = rules->corridors[i].ceiling;
                if (rules->corridors[i].storyVar != 0
                 && VarGet(rules->corridors[i].storyVar) < rules->corridors[i].storyValue)
                    *ceiling = rules->corridors[i].storyCeiling;
            }
            return TRUE;
        }
    }
    return FALSE;
}

#if LEVEL_REMAP == TRUE
enum RemapRegion
{
    REMAP_NONE,
    REMAP_KANTO,
    REMAP_JOHTO,
    REMAP_HOENN,
};

// Region of the current map for the fixed levels (config/level_remap.h).
// FRLG maps are Kanto; Johto is every mapsec of Johto's corridor table (also its
// league rooms on Kanto's mapsec); Hoenn as IsHoennMapsec.
static enum RemapRegion GetRemapRegion(void)
{
    u16 mapsec = gMapHeader.regionMapSectionId;

    if (IsFrlgKantoMap())
        return REMAP_KANTO;
#if JOHTO_LEVEL_SCALING == TRUE
    if (FindCorridor(&sJohtoRules, mapsec, NULL, NULL))
        return REMAP_JOHTO;
#endif
    if (IsHoennMapsec(mapsec)
     || mapsec == MAPSEC_SOUTHERN_ISLAND
     || mapsec == MAPSEC_FARAWAY_ISLAND
     || mapsec == MAPSEC_BIRTH_ISLAND
     || mapsec == MAPSEC_BATTLE_FRONTIER
     || mapsec == MAPSEC_NAVEL_ROCK)
        return REMAP_HOENN;
    return REMAP_NONE;
}

static bool32 IsJohtoEntryMapsec(u16 mapsec)
{
    return mapsec == MAPSEC_ROUTE_26 || mapsec == MAPSEC_ROUTE_27 || mapsec == MAPSEC_TOHJO_FALLS;
}

// Original level -> fixed level of the region, rounded, 2..MAX_LEVEL.
static u8 RemapLevel(enum RemapRegion region, u8 level)
{
    s32 fromLo, fromHi, toLo, toHi, num, den, result;

    switch (region)
    {
    case REMAP_KANTO:
        fromLo = REMAP_KANTO_FROM_LO; fromHi = REMAP_KANTO_FROM_HI; toLo = REMAP_KANTO_TO_LO; toHi = REMAP_KANTO_TO_HI;
        break;
    case REMAP_JOHTO:
        if (IsJohtoEntryMapsec(gMapHeader.regionMapSectionId))
            return level < REMAP_JOHTO_ENTRY_MIN ? REMAP_JOHTO_ENTRY_MIN : level;
        fromLo = REMAP_JOHTO_FROM_LO; fromHi = REMAP_JOHTO_FROM_HI; toLo = REMAP_JOHTO_TO_LO; toHi = REMAP_JOHTO_TO_HI;
        break;
    case REMAP_HOENN:
        fromLo = REMAP_HOENN_FROM_LO; fromHi = REMAP_HOENN_FROM_HI; toLo = REMAP_HOENN_TO_LO; toHi = REMAP_HOENN_TO_HI;
        break;
    default:
        return level;
    }
    if (region == REMAP_JOHTO && level > fromHi)
    {
        // Above the story range (rematches, post-game): fromHi..MAX_LEVEL -> toHi..MAX_LEVEL.
        fromLo = fromHi; toLo = toHi; fromHi = MAX_LEVEL; toHi = MAX_LEVEL;
    }
    num = ((s32)level - fromLo) * (toHi - toLo);
    den = fromHi - fromLo;
    result = toLo + (num >= 0 ? (num + den / 2) / den : -((-num + den / 2) / den));
    if (result < 2)
        result = 2;
    if (result > MAX_LEVEL)
        result = MAX_LEVEL;
    return result;
}

// Fixed level of a trainer Pokemon on the current map.
static u8 RemapTrainerLevel(const struct Trainer *trainer, u8 level)
{
    // Kanto: the levels of trainers_frlg.party. Johto/Hoenn: fixed levels from
    // the original ones.
    switch (GetRemapRegion())
    {
    case REMAP_KANTO:
        // HnS's Kanto leaders (Janine, Blue after the league change, the leader
        // rematches): Johto's ladder.
        if (trainer->trainerClass == TRAINER_CLASS_LEADER_KANTO_HNS)
            return RemapLevel(REMAP_JOHTO, level);
        return level;
    case REMAP_JOHTO:
        return RemapLevel(REMAP_JOHTO, level);
    case REMAP_HOENN:
        return RemapLevel(REMAP_HOENN, level);
    default:
        return level;
    }
}

#if REMATCH_LEVEL_BAND == TRUE
#define REMATCH_BAND_STEPS_PER_REGION 10 // badges 0-8, title

static const u8 sRematchBandPlayerLevels[] = REMATCH_BAND_PLAYER_LEVELS;
STATIC_ASSERT(ARRAY_COUNT(sRematchBandPlayerLevels) == 3 * REMATCH_BAND_STEPS_PER_REGION, sRematchBandPlayerLevelsCount);

static u32 GetBandBadgeStep(u32 badges)
{
    return badges < REMATCH_BAND_STEPS_PER_REGION - 1 ? badges : REMATCH_BAND_STEPS_PER_REGION - 2;
}

// Progress step for the band, only moves forward: Kanto badges until the Kanto title,
// then Johto badges until the Johto title, then Hoenn badges, then the Hoenn title.
static u32 GetRematchProgressStep(void)
{
    if (!FlagGet(FLAG_IS_KANTO_CHAMPION))
        return GetBandBadgeStep(GetKantoBadgeCount());
    if (!FlagGet(FLAG_IS_JOHTO_CHAMPION))
        return REMATCH_BAND_STEPS_PER_REGION + GetBandBadgeStep(GetJohtoBadgeCount());
    if (!FlagGet(FLAG_IS_HOENN_CHAMPION))
        return 2 * REMATCH_BAND_STEPS_PER_REGION + GetBandBadgeStep(GetHoennBadgeCount());
    return 3 * REMATCH_BAND_STEPS_PER_REGION - 1;
}

// Ace of a league rematch at P plus this offset, by room (GetLeagueRematchRoom).
static const s8 sLeagueRoomOffsets[LEAGUE_ROOM_COUNT] =
{
    [LEAGUE_ROOM_NONE]     = 0,
    [LEAGUE_ROOM_1]        = LEAGUE_ROOM_1_OFFSET,
    [LEAGUE_ROOM_2]        = LEAGUE_ROOM_2_OFFSET,
    [LEAGUE_ROOM_3]        = LEAGUE_ROOM_3_OFFSET,
    [LEAGUE_ROOM_4]        = LEAGUE_ROOM_4_OFFSET,
    [LEAGUE_ROOM_CHAMPION] = LEAGUE_CHAMPION_OFFSET,
};

// level, ace: fixed levels. The ace goes into [P + low, P + high], the others keep
// their distance to it.
static u8 ApplyRematchLevelBand(u8 level, u8 ace, s32 low, s32 high)
{
    s32 playerLevel = sRematchBandPlayerLevels[GetRematchProgressStep()];
    s32 target = ace, result;

    if (target < playerLevel + low)
        target = playerLevel + low;
    if (target > playerLevel + high)
        target = playerLevel + high;
    result = target - ((s32)ace - level);
    if (result < 2)
        result = 2;
    if (result > MAX_LEVEL)
        result = MAX_LEVEL;
    return result;
}
#endif

// Percent of the experience for one receiving Pokemon: receiverLevel is that
// Pokemon's own level, so every receiver is judged on its own (config/level_remap.h).
u32 GetRemapExpPercent(u8 receiverLevel, u8 opponentLevel)
{
    u32 percent, system = GetExpSystem();
    u32 above = REMAP_EXP_SOFT_ABOVE, abovePercent = REMAP_EXP_SOFT_ABOVE_PERCENT;
    bool32 settled = TRUE;

    if (system == OPTIONS_EXP_SYSTEM_NORMAL)
        return 100;

    switch (GetRemapRegion())
    {
    case REMAP_KANTO:
        // HYBRID: Kanto at the low factor for every level.
        if (system == OPTIONS_EXP_SYSTEM_HYBRID || receiverLevel <= REMAP_EXP_KANTO_LOW_UNTIL)
            percent = REMAP_EXP_KANTO_LOW_PERCENT;
        else
            percent = REMAP_EXP_KANTO_PERCENT;
        settled = FlagGet(FLAG_BADGE03_GET);
        break;
    case REMAP_JOHTO:
        percent = REMAP_EXP_JOHTO_PERCENT;
        break;
    default:
        percent = REMAP_EXP_HOENN_PERCENT;
        break;
    }
    if (system == OPTIONS_EXP_SYSTEM_HYBRID)
    {
        above = REMAP_EXP_HYBRID_ABOVE;
        abovePercent = REMAP_EXP_HYBRID_ABOVE_PERCENT;
    }
    if (receiverLevel > opponentLevel + above)
        percent = percent * abovePercent / 100;
    else if (settled && receiverLevel + REMAP_EXP_SOFT_BELOW < opponentLevel)
        percent = 100;
    return percent;
}

// Surf and fishing in Johto and Hoenn use the grass range of the map (remapped
// land levels), maps without grass the grass of a neighbour map: first this
// table, then the map's own land table, then its map connections.
struct WaterGrassDonor
{
    u16 map;
    u16 donor;
};

static const struct WaterGrassDonor sWaterGrassDonors[] =
{
    // Johto
    { MAP_OLIVINE_CITY_HNS,                 MAP_ROUTE39_HNS },
    { MAP_OLIVINE_CITY_PORT_OUTSIDE_HNS,    MAP_ROUTE39_HNS },
    { MAP_ROUTE40_HNS,                      MAP_ROUTE39_HNS },
    { MAP_ROUTE41_HNS,                      MAP_ROUTE39_HNS },
    { MAP_CIANWOOD_CITY_HNS,                MAP_ROUTE39_HNS },
    { MAP_CLIFF_EDGE_GATE_HNS,              MAP_ROUTE47_HNS },
    { MAP_DRAGONS_DEN_CAVERN_HNS,           MAP_ICE_PATH_B1F_HNS },
    { MAP_LAKE_OF_RAGE_HNS,                 MAP_ROUTE43_HNS },
    // Hoenn
    { MAP_ROUTE105,                         MAP_ROUTE104 },
    { MAP_ROUTE106,                         MAP_GRANITE_CAVE_1F },
    { MAP_DEWFORD_TOWN,                     MAP_GRANITE_CAVE_1F },
    { MAP_ROUTE107,                         MAP_GRANITE_CAVE_1F },
    { MAP_ROUTE108,                         MAP_ROUTE110 },
    { MAP_ABANDONED_SHIP_ROOMS_B1F,         MAP_ROUTE110 },
    { MAP_ABANDONED_SHIP_HIDDEN_FLOOR_CORRIDORS, MAP_ROUTE110 },
    { MAP_ROUTE109,                         MAP_ROUTE110 },
    { MAP_SLATEPORT_CITY,                   MAP_ROUTE110 },
    { MAP_PETALBURG_CITY,                   MAP_ROUTE102 },
    { MAP_LILYCOVE_CITY,                    MAP_ROUTE121 },
    { MAP_ROUTE122,                         MAP_MT_PYRE_1F },
    { MAP_ROUTE124,                         MAP_SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM },
    { MAP_UNDERWATER_ROUTE124,              MAP_SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM },
    { MAP_ROUTE125,                         MAP_SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM },
    { MAP_MOSSDEEP_CITY,                    MAP_SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM },
    { MAP_ROUTE126,                         MAP_SEAFLOOR_CAVERN_ROOM1 },
    { MAP_UNDERWATER_ROUTE126,              MAP_SEAFLOOR_CAVERN_ROOM1 },
    { MAP_ROUTE127,                         MAP_SEAFLOOR_CAVERN_ROOM1 },
    { MAP_ROUTE128,                         MAP_SEAFLOOR_CAVERN_ROOM1 },
    { MAP_SEAFLOOR_CAVERN_ENTRANCE,         MAP_SEAFLOOR_CAVERN_ROOM1 },
    { MAP_SOOTOPOLIS_CITY,                  MAP_CAVE_OF_ORIGIN_ENTRANCE },
    { MAP_EVER_GRANDE_CITY,                 MAP_VICTORY_ROAD_1F },
    // Route 130's grass is Mirage Island (5 to 50), not a fitting range
    { MAP_ROUTE129,                         MAP_SKY_PILLAR_1F },
    { MAP_ROUTE130,                         MAP_SKY_PILLAR_1F },
    { MAP_ROUTE131,                         MAP_SKY_PILLAR_1F },
    { MAP_PACIFIDLOG_TOWN,                  MAP_SKY_PILLAR_1F },
    { MAP_ROUTE132,                         MAP_SKY_PILLAR_1F },
    { MAP_ROUTE133,                         MAP_SKY_PILLAR_1F },
    { MAP_ROUTE134,                         MAP_SKY_PILLAR_1F },
};

static u32 FindWildMonHeaderId(u32 mapGroup, u32 mapNum)
{
    u32 i;

    for (i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        if (gWildMonHeaders[i].mapGroup == mapGroup && gWildMonHeaders[i].mapNum == mapNum)
            return i;
    }
    return HEADER_NONE;
}

// Original min and max level of the header's grass (same time of day variant
// as the grass encounters use). FALSE without grass or with placeholder slots only.
static bool32 GetGrassLevelRange(u32 headerId, u8 *lo, u8 *hi)
{
    const struct WildPokemonInfo *info;
    u32 i, min = MAX_LEVEL, max = 0;

    if (headerId == HEADER_NONE)
        return FALSE;
    info = gWildMonHeaders[headerId].encounterTypes[GetTimeOfDayForEncounters(headerId, WILD_AREA_LAND)].landMonsInfo;
    if (info == NULL || info->wildPokemon == NULL)
        return FALSE;
    for (i = 0; i < LAND_WILD_COUNT; i++)
    {
        if (info->wildPokemon[i].species == SPECIES_NONE)
            continue;
        if (info->wildPokemon[i].minLevel < min)
            min = info->wildPokemon[i].minLevel;
        if (info->wildPokemon[i].maxLevel > max)
            max = info->wildPokemon[i].maxLevel;
    }
    if (max == 0)
        return FALSE;
    *lo = min;
    *hi = max;
    return TRUE;
}

static bool32 GetWaterGrassRange(u8 *lo, u8 *hi)
{
    u32 i, mapGroup = gSaveBlock1Ptr->location.mapGroup, mapNum = gSaveBlock1Ptr->location.mapNum;
    const struct MapConnections *connections;

    for (i = 0; i < ARRAY_COUNT(sWaterGrassDonors); i++)
    {
        if (MAP_GROUP(sWaterGrassDonors[i].map) == mapGroup && MAP_NUM(sWaterGrassDonors[i].map) == mapNum)
            return GetGrassLevelRange(FindWildMonHeaderId(MAP_GROUP(sWaterGrassDonors[i].donor), MAP_NUM(sWaterGrassDonors[i].donor)), lo, hi);
    }
    if (GetGrassLevelRange(GetCurrentMapWildMonHeaderId(), lo, hi))
        return TRUE;
    connections = gMapHeader.connections;
    if (connections == NULL)
        return FALSE;
    for (i = 0; i < (u32)connections->count; i++)
    {
        if (GetGrassLevelRange(FindWildMonHeaderId(connections->connections[i].mapGroup, connections->connections[i].mapNum), lo, hi))
            return TRUE;
    }
    return FALSE;
}
#endif

// NULL = no scaling on the current map.
static const struct ScalingRules *GetScalingRules(void)
{
    u16 mapsec = gMapHeader.regionMapSectionId;

    // Kanto's first run keeps the hand-set levels; scaling starts with
    // the Kanto title.
    if (IsFrlgKantoMap())
    {
#if KANTO_LEVEL_SCALING == TRUE
        if (FlagGet(sKantoRules.titleFlag))
            return &sKantoRules;
#endif
        return NULL;
    }
#if JOHTO_LEVEL_SCALING == TRUE
    if (FindCorridor(&sJohtoRules, mapsec, NULL, NULL))
        return &sJohtoRules;
#endif
#if HOENN_LEVEL_SCALING == TRUE
    if (IsHoennMapsec(mapsec))
        return &sHoennRules;
#endif
    return NULL;
}

bool32 LevelScalingActive(void)
{
    return GetScalingRules() != NULL;
}

// Anchor: mean of the three highest party levels (fewer Pokemon: their mean), rounded,
// but at least the highest level - SCALING_ANCHOR_MAX_DROP. Eggs excluded (0 = no Pokemon).
// Only the first partySlots party slots count.
static u8 GetScalingAnchor(u32 partySlots)
{
    u8 top[3] = {0}; // highest first
    u32 i, j, count = 0, sum = 0, anchor;

    for (i = 0; i < partySlots; i++)
    {
        u8 level, temp;

        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES, NULL) == SPECIES_NONE)
            continue;
        if (GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG, NULL))
            continue;
        level = GetMonData(&gPlayerParty[i], MON_DATA_LEVEL, NULL);
        for (j = 0; j < ARRAY_COUNT(top); j++)
        {
            if (level > top[j])
                SWAP(level, top[j], temp);
        }
        if (count < ARRAY_COUNT(top))
            count++;
    }
    if (count == 0)
        return 0;
    for (i = 0; i < count; i++)
        sum += top[i];
    anchor = (sum + count / 2) / count;
    if (anchor + SCALING_ANCHOR_MAX_DROP < top[0])
        anchor = top[0] - SCALING_ANCHOR_MAX_DROP;
    return anchor;
}

// Room of the current map, NULL if it has none.
static const struct ScalingRoom *FindScalingRoom(const struct ScalingRules *rules)
{
    u32 i;
    u16 map = gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8);

    for (i = 0; i < rules->roomCount; i++)
    {
        if (rules->rooms[i].map == map)
            return &rules->rooms[i];
    }
    return NULL;
}

// room: replaces the corridor of the map section (trainers only), may be NULL.
static void GetCorridor(const struct ScalingRules *rules, const struct ScalingRoom *room, u8 *floor, u8 *ceiling)
{
    *floor = rules->defaultFloor;
    *ceiling = rules->defaultCeiling;
    if (room != NULL)
    {
        *floor = room->floor;
        *ceiling = room->ceiling;
    }
    else
    {
        FindCorridor(rules, gMapHeader.regionMapSectionId, floor, ceiling);
    }
    // After the region's title only the floor stays.
    if (FlagGet(rules->titleFlag) && *ceiling < rules->titleCeiling)
        *ceiling = rules->titleCeiling;
}

static u8 ClampScaledLevel(const struct ScalingRules *rules, s32 level, u8 floor, u8 ceiling)
{
    if (level < floor)
        level = floor;
    if (level > ceiling)
        level = ceiling;
    if (level < rules->minLevel)
        level = rules->minLevel;
    if (level > rules->maxLevel)
        level = rules->maxLevel;
    return level;
}

u8 ScaleWildMonLevel(u8 level)
{
    const struct ScalingRules *rules = GetScalingRules();
    s32 anchor, scaled, width;
    u8 floor, ceiling;

#if LEVEL_REMAP == TRUE
    if (GetRemapRegion() == REMAP_KANTO)
        return level; // Kanto's wild levels are already set in wild_encounters.json
    return RemapLevel(GetRemapRegion(), level);
#endif
    if (rules == NULL)
        return level;
    anchor = GetScalingAnchor(PARTY_SIZE);
    if (anchor == 0)
        return level;

    // Wild band: anchor - BELOW .. anchor - ABOVE, uniformly distributed.
    width = rules->wildBelow - rules->wildAbove + 1;
    scaled = anchor - rules->wildBelow + (s32)(Random() % width);

    GetCorridor(rules, NULL, &floor, &ceiling);
    scaled = ClampScaledLevel(rules, scaled, floor, ceiling);
    if (rules->originalLevelIsFloor && scaled < level)
        scaled = level;
    return scaled;
}

// Surf and fishing: the original level's place in the table's own range, moved
// into the grass range of the map (Johto, Hoenn). Elsewhere as ScaleWildMonLevel.
u8 ScaleWaterWildMonLevel(u8 level, const struct WildPokemon *mons, u32 count)
{
#if LEVEL_REMAP == TRUE
    enum RemapRegion region = GetRemapRegion();
    u8 grassLo, grassHi;
    s32 lo, hi, srcLo = MAX_LEVEL, srcHi = 0, den;
    u32 i;

    if ((region == REMAP_JOHTO || region == REMAP_HOENN) && GetWaterGrassRange(&grassLo, &grassHi))
    {
        lo = RemapLevel(region, grassLo);
        hi = RemapLevel(region, grassHi);
        for (i = 0; i < count; i++)
        {
            if (mons[i].species == SPECIES_NONE)
                continue;
            if (mons[i].minLevel < srcLo)
                srcLo = mons[i].minLevel;
            if (mons[i].maxLevel > srcHi)
                srcHi = mons[i].maxLevel;
        }
        if (level < srcLo)
            level = srcLo;
        if (level > srcHi)
            level = srcHi;
        den = srcHi - srcLo;
        if (den <= 0)
            return lo + Random() % (hi - lo + 1);
        return lo + ((level - srcLo) * (hi - lo) + den / 2) / den;
    }
#endif
    return ScaleWildMonLevel(level);
}

u8 GetScalingCeiling(void)
{
    const struct ScalingRules *rules = GetScalingRules();
    u8 floor, ceiling;

#if LEVEL_REMAP == TRUE
    return 0; // fixed levels: the catch malus follows the badge tables alone
#endif
    if (rules == NULL)
        return 0;
    GetCorridor(rules, NULL, &floor, &ceiling);
    return ceiling;
}

// Static and scripted encounters and roamers on maps with Johto's or Hoenn's rules: at
// least the top of the map's wild band.
// Pass-through elsewhere (Kanto keeps its levels).
u8 ScaleStaticMonLevel(u8 level)
{
    const struct ScalingRules *rules = GetScalingRules();
    s32 anchor;
    u8 floor, ceiling, top;

#if LEVEL_REMAP == TRUE
    return level; // scripted levels are set by hand for their place in the story
#endif
    if (rules == NULL || !rules->staticFloor)
        return level;
    anchor = GetScalingAnchor(PARTY_SIZE);
    if (anchor == 0)
        return level;
    GetCorridor(rules, NULL, &floor, &ceiling);
    top = ClampScaledLevel(rules, anchor - rules->wildAbove, floor, ceiling);
    if (top > level)
        return top;
    return level;
}

// One row of sTrainerEvoLevels.
struct TrainerEvoLevel
{
    u16 species;
    u8 level;
};

#include "data/trainer_evo_levels.h"

// Level from which a scaled trainer Pokemon takes a stone, trade or condition-only
// evolution into targetSpecies; fallback for species missing in the table.
static u8 GetTrainerEvoLevel(u16 targetSpecies, u8 fallback)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTrainerEvoLevels); i++)
    {
        if (sTrainerEvoLevels[i].species == targetSpecies)
            return sTrainerEvoLevels[i].level;
    }
    return fallback;
}

// Rare forms and special evolutions ScaleTrainerMonSpecies never picks.
static const u16 sTrainerEvoExcluded[] =
{
    SPECIES_DUDUNSPARCE_THREE_SEGMENT,
    SPECIES_URSALUNA_BLOODMOON,
    SPECIES_MAUSHOLD_THREE,
};

static bool32 IsTrainerEvoExcluded(u16 species)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTrainerEvoExcluded); i++)
    {
        if (sTrainerEvoExcluded[i] == species)
            return TRUE;
    }
    return FALSE;
}

// Fixed pseudo-random value per trainer, party slot and evolution step (lowbias32 mix).
static u32 TrainerEvoHash(u16 trainerId, u8 partyIndex, u8 step)
{
    u32 hash = trainerId | ((u32)partyIndex << 16) | ((u32)step << 24);

    hash ^= hash >> 16;
    hash *= 0x7FEB352D;
    hash ^= hash >> 15;
    hash *= 0x846CA68B;
    hash ^= hash >> 16;
    return hash;
}

// Trainer Pokemon only: evolves up to two steps if the scaled level allows it.
// Level evolutions at their level; stone, trade and level-0 (condition-only) ones
// at GetTrainerEvoLevel.
// Each step is skipped with evoSkipPercent, which also ends the evolution, but not
// once the scaled level is evoSkipMaxOver above the step's lowest evolution level.
// Skips and branches come from TrainerEvoHash.
// Call right after ScaleTrainerMonLevel or ScalePartnerMonLevel for the same Pokemon.
// partyIndex: its index in the trainer's party data.
u16 ScaleTrainerMonSpecies(u16 species, u8 scaledLevel, u16 trainerId, u8 partyIndex)
{
    const struct ScalingRules *rules = GetScalingRules();
    u32 step, i, j;

#if LEVEL_REMAP == TRUE
    // Kanto: species as written. Phone rematches (band levels) evolve with Kanto's
    // rules, also before the Kanto title.
    if (IsFrlgKantoMap())
    {
        if (!IsNormalPhoneRematchBattle(trainerId))
            return species;
#if KANTO_LEVEL_SCALING == TRUE
        rules = &sKantoRules;
#endif
    }
#endif
    if (rules == NULL || rules->trainerEvolve != TRUE)
        return species;

    for (step = 0; step < 2; step++)
    {
        const struct Evolution *evos = GetSpeciesEvolutions(species);
        u16 candidates[8];
        u32 count = 0, hash, minThreshold = 0xFF;

        if (evos == NULL)
            break;
        for (i = 0; evos[i].method != EVOLUTIONS_END && count < ARRAY_COUNT(candidates); i++)
        {
            u16 threshold;
            if (IsTrainerEvoExcluded(evos[i].targetSpecies))
                continue;
            switch (evos[i].method)
            {
            case EVO_LEVEL:
            case EVO_LEVEL_BATTLE_ONLY:
                // Level 0: condition-only (friendship, move, place), like stone/trade.
                if (evos[i].param != 0)
                    threshold = evos[i].param;
                else
                    threshold = GetTrainerEvoLevel(evos[i].targetSpecies, rules->evoOtherLevel);
                break;
            case EVO_ITEM:
            case EVO_TRADE:
                threshold = GetTrainerEvoLevel(evos[i].targetSpecies, rules->evoOtherLevel);
                break;
            default:
                continue;
            }
            if (scaledLevel < threshold)
                continue;
            if (threshold < minThreshold)
                minThreshold = threshold;
            // Each target once (Eevee: 12 evolutions into 8 species).
            for (j = 0; j < count; j++)
            {
                if (candidates[j] == evos[i].targetSpecies)
                    break;
            }
            if (j == count)
                candidates[count++] = evos[i].targetSpecies;
        }
        if (count == 0)
            break;
        hash = TrainerEvoHash(trainerId, partyIndex, step);
        if ((hash & 0xFFFF) % 100 < rules->evoSkipPercent
         && (rules->evoSkipMaxOver == 0 || scaledLevel < minThreshold + rules->evoSkipMaxOver))
            break;
        species = candidates[(hash >> 16) % count];
    }
    return species;
}

// Trainer classes that get the boss extra levels.
static bool32 IsBossTrainer(const struct Trainer *trainer)
{
    switch (trainer->trainerClass)
    {
    // Hoenn
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_MAGMA_LEADER:
    case TRAINER_CLASS_MAGMA_ADMIN:
    case TRAINER_CLASS_AQUA_LEADER:
    case TRAINER_CLASS_AQUA_ADMIN:
    case TRAINER_CLASS_RIVAL: // May and Wally
    // Johto
    case TRAINER_CLASS_LEADER_HNS:
    case TRAINER_CLASS_LEADER_KANTO_HNS:
    case TRAINER_CLASS_ELITE_FOUR_HNS:
    case TRAINER_CLASS_CHAMPION_HNS:
    case TRAINER_CLASS_ROCKET_ADMIN_HNS:
    case TRAINER_CLASS_RIVAL_HNS:
    // Kanto
    case TRAINER_CLASS_LEADER_FRLG:
    case TRAINER_CLASS_ELITE_FOUR_FRLG:
    case TRAINER_CLASS_CHAMPION_FRLG:
    case TRAINER_CLASS_BOSS_FRLG:
    case TRAINER_CLASS_RIVAL_LATE_FRLG:
        return TRUE;
    default:
        return FALSE;
    }
}

// Trainer band of rules. partyMaxLevel: highest original level in the party.
// In a battle with an in-game partner the anchor counts only the player's own
// slots (the partner's team fills the last MULTI_PARTY_SIZE).
// room: own band top and corridor of the map (opponents only), may be NULL.
static u8 ScaleToTrainerBand(const struct ScalingRules *rules, u8 level, u8 partyMaxLevel, bool32 isBoss, const struct ScalingRoom *room)
{
    s32 anchor, top, scaled;
    u8 floor, ceiling;

    if (partyMaxLevel >= rules->fixedMinLevel)
        return level;

    if (gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER)
        anchor = GetScalingAnchor(PARTY_SIZE - MULTI_PARTY_SIZE);
    else
        anchor = GetScalingAnchor(PARTY_SIZE);
    if (anchor == 0 || partyMaxLevel == 0)
        return level;

    // The ace goes to the top of the band, the others keep their distance to it.
    top = anchor + rules->trainerAbove;
    if (room != NULL)
        top += room->extra;
    else if (isBoss)
        top += rules->bossExtra;
    scaled = top - (s32)(partyMaxLevel - level);
    if (scaled < anchor - rules->trainerBelow)
        scaled = anchor - rules->trainerBelow;

    GetCorridor(rules, room, &floor, &ceiling);
    scaled = ClampScaledLevel(rules, scaled, floor, ceiling);
    if (rules->originalLevelIsFloor && scaled < level)
        scaled = level;
    return scaled;
}

// partyMaxLevel: highest original level in the trainer's party.
u8 ScaleTrainerMonLevel(const struct Trainer *trainer, u16 trainerId, u8 level, u8 partyMaxLevel)
{
    const struct ScalingRules *rules = GetScalingRules();

#if LEVEL_REMAP == TRUE
#if REMATCH_LEVEL_BAND == TRUE
    // Phone rematches: up to the player's level. Gym leader rematches of all regions:
    // just above. Elite Four and champion rematches: a fixed offset per room. All
    // follow the progress step.
    u32 room;

    if (partyMaxLevel != 0 && IsNormalPhoneRematchBattle(trainerId))
        return ApplyRematchLevelBand(RemapTrainerLevel(trainer, level), RemapTrainerLevel(trainer, partyMaxLevel),
                                     -REMATCH_BAND_BELOW, -REMATCH_BAND_ABOVE);
    if (partyMaxLevel != 0 && IsLeaderRematchBattle(trainerId))
        return ApplyRematchLevelBand(RemapTrainerLevel(trainer, level), RemapTrainerLevel(trainer, partyMaxLevel),
                                     LEADER_REMATCH_BAND_LOW, LEADER_REMATCH_BAND_HIGH);
    room = GetLeagueRematchRoom(trainerId);
    if (partyMaxLevel != 0 && room != LEAGUE_ROOM_NONE)
        return ApplyRematchLevelBand(RemapTrainerLevel(trainer, level), RemapTrainerLevel(trainer, partyMaxLevel),
                                     sLeagueRoomOffsets[room], sLeagueRoomOffsets[room]);
#endif
    return RemapTrainerLevel(trainer, level);
#endif
    if (rules == NULL)
        return level;
    return ScaleToTrainerBand(rules, level, partyMaxLevel, IsBossTrainer(trainer), FindScalingRoom(rules));
}

// partyMaxLevel: highest original level in the partner's party.
u8 ScalePartnerMonLevel(u8 level, u8 partyMaxLevel)
{
    const struct ScalingRules *rules = GetScalingRules();

#if LEVEL_REMAP == TRUE
    return RemapLevel(GetRemapRegion(), level);
#endif
    if (rules == NULL)
        return level;
    return ScaleToTrainerBand(rules, level, partyMaxLevel, FALSE, NULL);
}

#else // Pass-through without scaling (Emerald/FRLG build or switched off)

bool32 LevelScalingActive(void)
{
    return FALSE;
}

u8 ScaleWildMonLevel(u8 level)
{
    return level;
}

u8 ScaleWaterWildMonLevel(u8 level, const struct WildPokemon *mons, u32 count)
{
    return level;
}

u8 ScaleStaticMonLevel(u8 level)
{
    return level;
}

u8 GetScalingCeiling(void)
{
    return 0;
}

u8 ScaleTrainerMonLevel(const struct Trainer *trainer, u16 trainerId, u8 level, u8 partyMaxLevel)
{
    return level;
}

u8 ScalePartnerMonLevel(u8 level, u8 partyMaxLevel)
{
    return level;
}

u16 ScaleTrainerMonSpecies(u16 species, u8 scaledLevel, u16 trainerId, u8 partyIndex)
{
    return species;
}

u32 GetRemapExpPercent(u8 receiverLevel, u8 opponentLevel)
{
    return 100;
}

#endif

// EXP system of the challenge menu; values outside the range count as Jade.
u32 GetExpSystem(void)
{
    u32 system = gSaveBlock3Ptr->challengeSettings.tx_Challenges_ExpSystem;

    if (system >= OPTIONS_EXP_SYSTEM_COUNT)
        return OPTIONS_EXP_SYSTEM_JADE;
    return system;
}

#if defined(POKEMON_HNS)

// Visited flags of the Hoenn towns, set again on every map load.
static const struct { u16 mapSec; u16 flag; } sHoennVisitedFlags[] =
{
    { MAPSEC_LITTLEROOT_TOWN,  FLAG_VISITED_LITTLEROOT_TOWN  },
    { MAPSEC_OLDALE_TOWN,      FLAG_VISITED_OLDALE_TOWN      },
    { MAPSEC_DEWFORD_TOWN,     FLAG_VISITED_DEWFORD_TOWN     },
    { MAPSEC_LAVARIDGE_TOWN,   FLAG_VISITED_LAVARIDGE_TOWN   },
    { MAPSEC_FALLARBOR_TOWN,   FLAG_VISITED_FALLARBOR_TOWN   },
    { MAPSEC_VERDANTURF_TOWN,  FLAG_VISITED_VERDANTURF_TOWN  },
    { MAPSEC_PACIFIDLOG_TOWN,  FLAG_VISITED_PACIFIDLOG_TOWN  },
    { MAPSEC_PETALBURG_CITY,   FLAG_VISITED_PETALBURG_CITY   },
    { MAPSEC_SLATEPORT_CITY,   FLAG_VISITED_SLATEPORT_CITY   },
    { MAPSEC_MAUVILLE_CITY,    FLAG_VISITED_MAUVILLE_CITY    },
    { MAPSEC_RUSTBORO_CITY,    FLAG_VISITED_RUSTBORO_CITY    },
    { MAPSEC_FORTREE_CITY,     FLAG_VISITED_FORTREE_CITY     },
    { MAPSEC_LILYCOVE_CITY,    FLAG_VISITED_LILYCOVE_CITY    },
    { MAPSEC_MOSSDEEP_CITY,    FLAG_VISITED_MOSSDEEP_CITY    },
    { MAPSEC_SOOTOPOLIS_CITY,  FLAG_VISITED_SOOTOPOLIS_CITY  },
    // Ever Grande City is left to its coord events above the waterfall.
};

void TrySetHoennVisitedFlag(void)
{
    u32 i;
    u32 mapSec = gMapHeader.regionMapSectionId;

    for (i = 0; i < ARRAY_COUNT(sHoennVisitedFlags); i++)
    {
        if (sHoennVisitedFlags[i].mapSec == mapSec)
        {
            FlagSet(sHoennVisitedFlags[i].flag);
            return;
        }
    }
}

#else

void TrySetHoennVisitedFlag(void) {}

#endif
