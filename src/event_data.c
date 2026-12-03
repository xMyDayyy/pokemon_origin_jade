#include "global.h"
#include "event_data.h"
#include "pokedex.h"
#include "sound.h"
#include "constants/songs.h"

#define SPECIAL_FLAGS_SIZE  (NUM_SPECIAL_FLAGS / 8)  // 8 flags per byte
#define TEMP_FLAGS_SIZE     (NUM_TEMP_FLAGS / 8)
#define DAILY_FLAGS_SIZE    ((NUM_DAILY_FLAGS + 7) / 8)
#define TEMP_VARS_SIZE      (NUM_TEMP_VARS * 2)      // 1/2 var per byte

EWRAM_DATA u16 gSpecialVar_0x8000 = 0;
EWRAM_DATA u16 gSpecialVar_0x8001 = 0;
EWRAM_DATA u16 gSpecialVar_0x8002 = 0;
EWRAM_DATA u16 gSpecialVar_0x8003 = 0;
EWRAM_DATA u16 gSpecialVar_0x8004 = 0;
EWRAM_DATA u16 gSpecialVar_0x8005 = 0;
EWRAM_DATA u16 gSpecialVar_0x8006 = 0;
EWRAM_DATA u16 gSpecialVar_0x8007 = 0;
EWRAM_DATA u16 gSpecialVar_0x8008 = 0;
EWRAM_DATA u16 gSpecialVar_0x8009 = 0;
EWRAM_DATA u16 gSpecialVar_0x800A = 0;
EWRAM_DATA u16 gSpecialVar_0x800B = 0;
EWRAM_DATA u16 gSpecialVar_Result = 0;
EWRAM_DATA u16 gSpecialVar_LastTalked = 0;
EWRAM_DATA u16 gSpecialVar_Facing = 0;
EWRAM_DATA u16 gSpecialVar_MonBoxId = 0;
EWRAM_DATA u16 gSpecialVar_MonBoxPos = 0;
EWRAM_DATA u16 gSpecialVar_Unused_0x8014 = 0;
EWRAM_DATA static u8 sSpecialFlags[SPECIAL_FLAGS_SIZE] = {0};

#if TESTING
#define TEST_FLAGS_SIZE     1
#define TEST_VARS_SIZE      8
EWRAM_DATA static u8 sTestFlags[TEST_FLAGS_SIZE] = {0};
EWRAM_DATA static u16 sTestVars[TEST_VARS_SIZE] = {0};
#endif // TESTING

extern u16 *const gSpecialVars[];

// A flag or var id without storage shows the assertf crash screen in the
// beta build (START resumes as before); off in make release.
#ifndef RELEASE
#define ASSERT_STORAGE(cond, kind, id) assertf(cond, kind " 0x%x has no storage", id)
#else
#define ASSERT_STORAGE(cond, kind, id)
#endif

// Capped at 8: every consumer indexes 8-entry tables with the count this yields.
const u16 gBadgeFlags[NUM_BADGES_CAPPED] =
{
    FLAG_BADGE01_GET,
    FLAG_BADGE02_GET,
    FLAG_BADGE03_GET,
    FLAG_BADGE04_GET,
    FLAG_BADGE05_GET,
    FLAG_BADGE06_GET,
    FLAG_BADGE07_GET,
    FLAG_BADGE08_GET,
};

void InitEventData(void)
{
    memset(gSaveBlock1Ptr->flags, 0, sizeof(gSaveBlock1Ptr->flags));
    memset(gSaveBlock1Ptr->vars, 0, sizeof(gSaveBlock1Ptr->vars));
    memset(gSaveBlock3Ptr->varsFrlg, 0, sizeof(gSaveBlock3Ptr->varsFrlg));
    memset(gSaveBlock3Ptr->flagsFrlg, 0, sizeof(gSaveBlock3Ptr->flagsFrlg));
    memset(gSaveBlock3Ptr->flagsFrlgTrainers, 0, sizeof(gSaveBlock3Ptr->flagsFrlgTrainers));
    memset(sSpecialFlags, 0, sizeof(sSpecialFlags));
}

void ClearTempFieldEventData(void)
{
    memset(&gSaveBlock1Ptr->flags[TEMP_FLAGS_START / 8], 0, TEMP_FLAGS_SIZE);
    memset(&gSaveBlock1Ptr->vars[TEMP_VARS_START - VARS_START], 0, TEMP_VARS_SIZE);
    FlagClear(FLAG_SYS_ENC_UP_ITEM);
    FlagClear(FLAG_SYS_ENC_DOWN_ITEM);
    FlagClear(FLAG_SYS_USE_STRENGTH);
    FlagClear(FLAG_SYS_CTRL_OBJ_DELETE);
    FlagClear(FLAG_NURSE_UNION_ROOM_REMINDER);
}

// Origin Jade: song of the PokeCom radio station the player tuned in, 0 = radio off.
// Kept in VAR_RADIO_MUSIC, so it survives map changes, saving and loading; where it
// plays and where map music wins is decided by Overworld_GetRadioMusic (overworld.c).
u16 GetRadioStationMusic(void)
{
    u16 song = VarGet(VAR_RADIO_MUSIC);

    switch (song)
    {
    case MUS_HG_RADIO_OAK:
    case MUS_HG_RADIO_MARCH:
    case MUS_HG_RADIO_LULLABY:
    case MUS_HG_RADIO_JINGLE:
    case MUS_HG_RADIO_BUENA:
    case MUS_HG_RADIO_UNOWN:
    case MUS_HG_RADIO_POKE_FLUTE:
    case MUS_HG_RADIO_ROCKET:
    case MUS_HG_ROCKET_TAKEOVER:
        return song;
    default:
        return 0;
    }
}

// Origin Jade: TRUE while the radio plays this song right now. Battles, scripted music
// and the maps that keep their own music (gyms, league...) pause it, and so its effects.
bool32 IsRadioMusicPlaying(u16 song)
{
    return song != 0 && GetRadioStationMusic() == song && GetCurrentMapMusic() == song;
}

// Special: the Poke Flute channel wakes the sleeping Snorlax (Route 12 and 16).
bool8 IsRadioPokeFlutePlaying(void)
{
    return IsRadioMusicPlaying(MUS_HG_RADIO_POKE_FLUTE);
}

void ClearDailyFlags(void)
{
#if IS_HNS
    u16 i;
    for (i = DAILY_FLAGS_START; i <= DAILY_FLAGS_END; i++)
        FlagClear(i);
    FlagClear(FLAG_HOENN_PICKED_LOTO_TICKET);
#else
    memset(&gSaveBlock1Ptr->flags[DAILY_FLAGS_START / 8], 0, DAILY_FLAGS_SIZE);
#endif
}

void DisableNationalPokedex(void)
{
    u16 *nationalDexVar = GetVarPointer(VAR_NATIONAL_DEX);
    gSaveBlock2Ptr->pokedex.nationalMagic = 0;
    *nationalDexVar = 0;
    FlagClear(FLAG_SYS_NATIONAL_DEX);
}

void EnableNationalPokedex(void)
{
    u16 *nationalDexVar = GetVarPointer(VAR_NATIONAL_DEX);
    gSaveBlock2Ptr->pokedex.nationalMagic = 0xDA;
    *nationalDexVar = 0x302;
    FlagSet(FLAG_SYS_NATIONAL_DEX);
    gSaveBlock2Ptr->pokedex.mode = DEX_MODE_NATIONAL;
    gSaveBlock2Ptr->pokedex.order = 0;
    ResetPokedexScrollPositions();
}

bool32 IsNationalPokedexEnabled(void)
{
    if (gSaveBlock2Ptr->pokedex.nationalMagic == 0xDA && VarGet(VAR_NATIONAL_DEX) == 0x302 && FlagGet(FLAG_SYS_NATIONAL_DEX))
        return TRUE;
    else
        return FALSE;
}

void DisableMysteryEvent(void)
{
    FlagClear(FLAG_SYS_MYSTERY_EVENT_ENABLE);
}

void EnableMysteryEvent(void)
{
    FlagSet(FLAG_SYS_MYSTERY_EVENT_ENABLE);
}

bool32 IsMysteryEventEnabled(void)
{
    return FlagGet(FLAG_SYS_MYSTERY_EVENT_ENABLE);
}

void DisableMysteryGift(void)
{
    FlagClear(FLAG_SYS_MYSTERY_GIFT_ENABLE);
}

void EnableMysteryGift(void)
{
    FlagSet(FLAG_SYS_MYSTERY_GIFT_ENABLE);
}

bool32 IsMysteryGiftEnabled(void)
{
    return FlagGet(FLAG_SYS_MYSTERY_GIFT_ENABLE);
}

void ClearMysteryGiftFlags(void)
{
    FlagClear(FLAG_MYSTERY_GIFT_DONE);
    FlagClear(FLAG_MYSTERY_GIFT_1);
    FlagClear(FLAG_MYSTERY_GIFT_2);
    FlagClear(FLAG_MYSTERY_GIFT_3);
    FlagClear(FLAG_MYSTERY_GIFT_4);
    FlagClear(FLAG_MYSTERY_GIFT_5);
    FlagClear(FLAG_MYSTERY_GIFT_6);
    FlagClear(FLAG_MYSTERY_GIFT_7);
    FlagClear(FLAG_MYSTERY_GIFT_8);
    FlagClear(FLAG_MYSTERY_GIFT_9);
    FlagClear(FLAG_MYSTERY_GIFT_10);
    FlagClear(FLAG_MYSTERY_GIFT_11);
    FlagClear(FLAG_MYSTERY_GIFT_12);
    FlagClear(FLAG_MYSTERY_GIFT_13);
    FlagClear(FLAG_MYSTERY_GIFT_14);
    FlagClear(FLAG_MYSTERY_GIFT_15);
}

void ClearMysteryGiftVars(void)
{
    VarSet(VAR_GIFT_PICHU_SLOT, 0);
    VarSet(VAR_GIFT_UNUSED_1, 0);
    VarSet(VAR_GIFT_UNUSED_2, 0);
    VarSet(VAR_GIFT_UNUSED_3, 0);
    VarSet(VAR_GIFT_UNUSED_4, 0);
    VarSet(VAR_GIFT_UNUSED_5, 0);
    VarSet(VAR_GIFT_UNUSED_6, 0);
    VarSet(VAR_GIFT_UNUSED_7, 0);
}

void DisableResetRTC(void)
{
    VarSet(VAR_RESET_RTC_ENABLE, 0);
    FlagClear(FLAG_SYS_RESET_RTC_ENABLE);
}

void EnableResetRTC(void)
{
    VarSet(VAR_RESET_RTC_ENABLE, 0x920);
    FlagSet(FLAG_SYS_RESET_RTC_ENABLE);
}

bool32 CanResetRTC(void)
{
    if (FlagGet(FLAG_SYS_RESET_RTC_ENABLE) && VarGet(VAR_RESET_RTC_ENABLE) == 0x920)
        return TRUE;
    else
        return FALSE;
}

u16 *GetVarPointer(u16 id)
{
    if (id < VARS_START)
        return NULL;
    else if (id >= FRLG_VARS_START && id <= FRLG_VARS_END)
        return &gSaveBlock3Ptr->varsFrlg[id - FRLG_VARS_START];
    // Origin Jade block, in SaveBlock3.
    else if (id >= OJ_VARS_START && id <= OJ_VARS_END)
        return &gSaveBlock3Ptr->varsOj[id - OJ_VARS_START];
    else if (id < SPECIAL_VARS_START)
    {
        ASSERT_STORAGE(id <= VARS_END, "var", id);
        return &gSaveBlock1Ptr->vars[id - VARS_START];
    }
#if TESTING
    else if (id >= TESTING_VARS_START)
        return &sTestVars[id - TESTING_VARS_START];
#endif // TESTING
    else
    {
        // 0xFFFF is the dummy x/y of script warps without coords (formatwarp).
        ASSERT_STORAGE(id <= SPECIAL_VARS_END || id == 0xFFFF, "var", id);
        return gSpecialVars[id - SPECIAL_VARS_START];
    }
}

u16 VarGet(u16 id)
{
    u16 *ptr = GetVarPointer(id);
    if (!ptr)
        return id;
    return *ptr;
}

u16 VarGetIfExist(u16 id)
{
    u16 *ptr = GetVarPointer(id);
    if (!ptr)
        return 65535;
    return *ptr;
}

bool8 VarSet(u16 id, u16 value)
{
    u16 *ptr = GetVarPointer(id);
    if (!ptr)
        return FALSE;
    *ptr = value;
    return TRUE;
}

u16 VarGetObjectEventGraphicsId(u8 id)
{
    return VarGet(VAR_OBJ_GFX_ID_0 + id);
}

#if IS_HNS
STATIC_ASSERT(FRLG_FLAGS_START > HOENN_FLAGS_END, sFrlgFlagsAboveHoenn);
STATIC_ASSERT((FRLG_FLAGS_END - FLAG_HIDDEN_ITEMS_START) < (1 << 13), sFrlgFlagsFitHiddenItemField);
STATIC_ASSERT((FRLG_FLAGS_START & 7) == 0, sFrlgFlagsBitAligned);

STATIC_ASSERT(FRLG_TRAINER_FLAGS_START > HOENN_FLAGS_END, sFrlgTrainerFlagsAboveHoenn);
STATIC_ASSERT(FRLG_TRAINER_FLAGS_START > FRLG_FLAGS_END, sFrlgTrainerFlagsAboveFrlgFlags);
STATIC_ASSERT(FRLG_TRAINER_FLAGS_END < SPECIAL_FLAGS_START, sFrlgTrainerFlagsBelowSpecial);
STATIC_ASSERT(HNS_REMATCH_TIER_FLAGS_START > FRLG_TRAINER_FLAGS_END, sRematchTierFlagsAboveFrlgTrainers);
STATIC_ASSERT(HNS_REMATCH_TIER_FLAGS_END < SPECIAL_FLAGS_START, sRematchTierFlagsBelowSpecial);

// Keep each window's base mod 8, or flags in existing saves shift.
STATIC_ASSERT((FRLG_TRAINER_FLAGS_START & 7) == ((0x500 + FRLG_TRAINER_OFFSET + 1) & 7), sFrlgTrainerFlagsBitAligned);
STATIC_ASSERT((HNS_REMATCH_TIER_FLAGS_START & 7) == ((0x500 + HNS_REMATCH_TIERS_START) & 7), sRematchTierFlagsBitAligned);

// HnS and Hoenn trainers (ids below the FRLG block) use TRAINER_FLAGS_START + id in SaveBlock1.
// Name the last ids of opponents.h and opponents_hns.h here.
STATIC_ASSERT(TRAINER_MAY_PLACEHOLDER < TRAINERS_COUNT_HNS && TRAINER_WALLACE_2 < TRAINERS_COUNT_HNS, sHnsTrainersCountAboveLastIds);
STATIC_ASSERT(TRAINER_FLAGS_START + TRAINERS_COUNT_HNS - 1 <= TRAINER_FLAGS_END, sHnsTrainerFlagsFitSaveBlock1);
STATIC_ASSERT(TRAINERS_COUNT_HNS <= FRLG_TRAINER_OFFSET + 1, sHnsTrainersBelowFrlgTrainers);

STATIC_ASSERT(OJ_TRAINER_FLAGS_HOENN_END < OJ_FLAGS_HOENN + OJ_FLAGS_HOENN_SIZE, sOjTrainerFlagsFitHoennSection);
STATIC_ASSERT(FLAG_HOENN_RECEIVED_HM_STRENGTH < OJ_FLAGS_HOENN + OJ_FLAGS_HOENN_SIZE, sOjHoennFlagsFitHoennSection);

// PokeCom rematch block (constants/flags_rematch.h), in SaveBlock1 rematchFlags.
STATIC_ASSERT(REMATCH_FLAGS_START > HNS_REMATCH_TIER_FLAGS_END, sRematchFlagsAboveTierFlags);
STATIC_ASSERT(REMATCH_FLAGS_START > OJ_FLAGS_END && REMATCH_FLAGS_START > FRLG_TRAINER_FLAGS_END, sRematchFlagsAboveOtherWindows);
STATIC_ASSERT(REMATCH_FLAGS_END < SPECIAL_FLAGS_START, sRematchFlagsBelowSpecial);
STATIC_ASSERT((REMATCH_FLAGS_START & 7) == 0, sRematchFlagsByteAligned);
STATIC_ASSERT(REMATCH_ARMED_FLAGS_START > REMATCH_REGISTERED_FLAGS_END, sRematchArmedAboveRegistered);
STATIC_ASSERT(REMATCH_MISC_FLAGS_START > REMATCH_ARMED_FLAGS_END, sRematchMiscAboveArmed);
#if FREE_MATCH_CALL == FALSE
STATIC_ASSERT(offsetof(struct SaveBlock1, objectEvents) - offsetof(struct SaveBlock1, rematchStepCounter) == REMATCH_SAVE_AREA_SIZE, sRematchSaveAreaSize);
#endif
#endif

u8 *GetFlagPointer(u16 id)
{
    if (id == 0)
        return NULL;
    else if (id >= FRLG_FLAGS_START && id <= FRLG_FLAGS_END)
        return &gSaveBlock3Ptr->flagsFrlg[(id - FRLG_FLAGS_START) / 8];
    // FRLG trainer flags, in SaveBlock3.
    else if (id >= FRLG_TRAINER_FLAGS_START && id <= FRLG_TRAINER_FLAGS_END)
        return &gSaveBlock3Ptr->flagsFrlgTrainers[(id - FRLG_TRAINER_FLAGS_START) / 8];
    // Rematch tier flags of Irwin/Derek/Beverly, in SaveBlock3.
    else if (id >= HNS_REMATCH_TIER_FLAGS_START && id <= HNS_REMATCH_TIER_FLAGS_END)
        return &gSaveBlock3Ptr->flagsHnsRematchTiers[(id - HNS_REMATCH_TIER_FLAGS_START) / 8];
    // Origin Jade block, in SaveBlock3.
    else if (id >= OJ_FLAGS_START && id <= OJ_FLAGS_END)
        return &gSaveBlock3Ptr->flagsOj[(id - OJ_FLAGS_START) / 8];
#if IS_HNS
    // PokeCom rematch block, in SaveBlock1.
    else if (id >= REMATCH_FLAGS_START && id <= REMATCH_FLAGS_END)
#if FREE_MATCH_CALL == FALSE
        return &gSaveBlock1Ptr->rematchFlags[(id - REMATCH_FLAGS_START) / 8];
#else
        return NULL;
#endif
#endif
    else if (id < SPECIAL_FLAGS_START)
    {
        ASSERT_STORAGE(id < FLAGS_COUNT, "flag", id);
        return &gSaveBlock1Ptr->flags[id / 8];
    }
#if TESTING
    else if (id >= TESTING_FLAGS_START)
        return &sTestFlags[(id - TESTING_FLAGS_START) / 8];
#endif // TESTING
    else
    {
        ASSERT_STORAGE(id <= SPECIAL_FLAGS_END, "flag", id);
        return &sSpecialFlags[(id - SPECIAL_FLAGS_START) / 8];
    }
}

u8 FlagSet(u16 id)
{
    u8 *ptr = GetFlagPointer(id);
    if (ptr)
        *ptr |= 1 << (id & 7);
    return 0;
}

u8 FlagToggle(u16 id)
{
    u8 *ptr = GetFlagPointer(id);
    if (ptr)
        *ptr ^= 1 << (id & 7);
    return 0;
}

u8 FlagClear(u16 id)
{
    u8 *ptr = GetFlagPointer(id);
    if (ptr)
        *ptr &= ~(1 << (id & 7));
    return 0;
}

bool8 FlagGet(u16 id)
{
    u8 *ptr = GetFlagPointer(id);

    if (!ptr)
        return FALSE;

    if (!(((*ptr) >> (id & 7)) & 1))
        return FALSE;

    return TRUE;
}
