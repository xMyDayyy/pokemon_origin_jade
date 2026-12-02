#include "global.h"
#include "event_data.h"
#include "boss_rematch_oj.h"
#include "rtc.h"
#include "string_util.h"
#include "strings.h"
#include "constants/boss_rematch_oj.h"
#include "constants/characters.h"
#include "constants/map_types.h"
#include "constants/rtc.h"
#include "event_scripts.h"

// Origin Jade: after a win over Blue, Silver or Steven the boss rests. Three RTC day
// changes later (two to three days) he calls on the PokeGear or PokeNav, then the
// rematch is open again until the next win. Without a working clock (RTC error) the
// call comes on the next outdoor step.
//
// VAR_BOSS_REMATCH holds a 4-bit counter per boss (BOSS_REMATCH_*):
//   0                    ready (also every save from before this feature)
//   BOSS_CALL_PENDING    the days are over, the call comes on the next outdoor step
//   2 to BOSS_COUNTER_WIN  resting, one RTC day change takes one off

#if IS_HNS

#define BOSS_COUNTER_BITS   4
#define BOSS_COUNTER_MASK   ((1 << BOSS_COUNTER_BITS) - 1)
#define BOSS_CALL_PENDING   1
#define BOSS_REST_DAYS      3
#define BOSS_COUNTER_WIN    (BOSS_CALL_PENDING + BOSS_REST_DAYS)

STATIC_ASSERT(BOSS_REMATCH_COUNT * BOSS_COUNTER_BITS <= 16, BossCountersFitVar);
STATIC_ASSERT(BOSS_COUNTER_WIN <= BOSS_COUNTER_MASK, BossCounterFitsBits);

static u32 GetBossCounter(u32 boss)
{
    return (VarGet(VAR_BOSS_REMATCH) >> (boss * BOSS_COUNTER_BITS)) & BOSS_COUNTER_MASK;
}

static void SetBossCounter(u32 boss, u32 value)
{
    u32 shift = boss * BOSS_COUNTER_BITS;
    u16 var = VarGet(VAR_BOSS_REMATCH) & ~(BOSS_COUNTER_MASK << shift);

    VarSet(VAR_BOSS_REMATCH, var | ((value & BOSS_COUNTER_MASK) << shift));
}

static EWRAM_DATA u8 sBossNames[BOSS_REMATCH_COUNT][PLAYER_NAME_LENGTH + 1] = {0};

static const u8 sText_StevenName[] = _(DE_EN("Troy", "STEVEN"));

// Blue's name as chosen in Kanto (like {RIVAL} on Kanto maps), Silver's as chosen in
// Johto, Steven's fixed name. Older saves may hold garbage: dest always ends.
static void CopyBossName(u8 *dest, u32 boss)
{
    switch (boss)
    {
    case BOSS_REMATCH_BLUE:
        if (gSaveBlock3Ptr->rivalNameKanto[0] != EOS)
            StringCopyN(dest, gSaveBlock3Ptr->rivalNameKanto, PLAYER_NAME_LENGTH);
        else
            StringCopy(dest, gText_ExpandedPlaceholder_Green);
        break;
    case BOSS_REMATCH_SILVER:
        if (gSaveBlock2Ptr->rivalName[0] != EOS)
            StringCopyN(dest, gSaveBlock2Ptr->rivalName, PLAYER_NAME_LENGTH);
        else
            StringCopy(dest, gText_ExpandedPlaceholder_Silver);
        break;
    default:
        StringCopy(dest, sText_StevenName);
        break;
    }
    dest[PLAYER_NAME_LENGTH] = EOS;
}

// Special (special or specialvar): id in VAR_0x8004.
bool16 IsBossRematchReady(void)
{
    gSpecialVar_Result = (gSpecialVar_0x8004 < BOSS_REMATCH_COUNT && GetBossCounter(gSpecialVar_0x8004) != 0) ? FALSE : TRUE;
    return gSpecialVar_Result;
}

// Special: id in VAR_0x8004, right after a won battle. A lost battle whites out before.
void StartBossRematchCooldown(void)
{
    if (gSpecialVar_0x8004 < BOSS_REMATCH_COUNT)
        SetBossCounter(gSpecialVar_0x8004, BOSS_COUNTER_WIN);
}

// Called on every RTC day change with the number of days passed (src/clock.c).
// The counter stops at BOSS_CALL_PENDING: only the call opens the rematch.
void UpdateBossRematchCooldowns(u16 days)
{
    u32 boss;

    for (boss = 0; boss < BOSS_REMATCH_COUNT; boss++)
    {
        u32 counter = GetBossCounter(boss);

        if (counter > BOSS_CALL_PENDING)
            SetBossCounter(boss, (counter - BOSS_CALL_PENDING > days) ? counter - days : BOSS_CALL_PENDING);
    }
}

// Step check (src/field_control_avatar.c): one pending call per outdoor step. Opens the
// rematch and starts Common_EventScript_BossRematchCall with the boss in VAR_0x8004 and
// his name in gStringVar1.
bool32 ShouldDoBossRematchCall(void)
{
    u32 boss;

    switch (gMapHeader.mapType)
    {
    case MAP_TYPE_TOWN:
    case MAP_TYPE_CITY:
    case MAP_TYPE_ROUTE:
    case MAP_TYPE_OCEAN_ROUTE:
        break;
    default:
        return FALSE;
    }

    for (boss = 0; boss < BOSS_REMATCH_COUNT; boss++)
    {
        // Without a working clock no day ever passes: the boss calls right away.
        if (GetBossCounter(boss) > BOSS_CALL_PENDING && (RtcGetErrorStatus() & RTC_ERR_FLAG_MASK))
            SetBossCounter(boss, BOSS_CALL_PENDING);
        if (GetBossCounter(boss) == BOSS_CALL_PENDING)
            break;
    }
    if (boss == BOSS_REMATCH_COUNT)
        return FALSE;

    SetBossCounter(boss, 0);
    gSpecialVar_0x8004 = boss;
    CopyBossName(gStringVar1, boss);
    return TRUE;
}

// Special: name of the boss in VAR_0x8004 into STR_VAR_1 (Common_EventScript_RegisterBoss).
void BufferBossName(void)
{
    CopyBossName(gStringVar1, gSpecialVar_0x8004);
}

// PokeCom list (src/pokenav_match_call_data.c): the name of Blue or Silver as the player
// chose it. One buffer per boss, the list prints both entries at once.
const u8 *GetBossMatchCallName(u32 boss)
{
    if (boss >= BOSS_REMATCH_COUNT)
        boss = BOSS_REMATCH_STEVEN;
    CopyBossName(sBossNames[boss], boss);
    return sBossNames[boss];
}

// PokeCom call to the boss after the first win: whether he waits for the rematch now
// or still trains until his own call.
void BufferBossMatchCallText(u32 boss, u8 *dest)
{
    static const u8 *const sReadyTexts[BOSS_REMATCH_COUNT] =
    {
        [BOSS_REMATCH_BLUE]   = Common_Text_BlueMatchCallReady,
        [BOSS_REMATCH_SILVER] = Common_Text_SilverMatchCallReady,
        [BOSS_REMATCH_STEVEN] = Common_Text_StevenMatchCallReady,
    };
    static const u8 *const sRestingTexts[BOSS_REMATCH_COUNT] =
    {
        [BOSS_REMATCH_BLUE]   = Common_Text_BlueMatchCallResting,
        [BOSS_REMATCH_SILVER] = Common_Text_SilverMatchCallResting,
        [BOSS_REMATCH_STEVEN] = Common_Text_StevenMatchCallResting,
    };

    if (boss >= BOSS_REMATCH_COUNT)
        boss = BOSS_REMATCH_STEVEN;
    if (GetBossCounter(boss) == 0)
        StringExpandPlaceholders(dest, sReadyTexts[boss]);
    else
        StringExpandPlaceholders(dest, sRestingTexts[boss]);
}

#else

bool16 IsBossRematchReady(void) { gSpecialVar_Result = TRUE; return TRUE; }
void StartBossRematchCooldown(void) {}
void UpdateBossRematchCooldowns(u16 days) {}
bool32 ShouldDoBossRematchCall(void) { return FALSE; }
void BufferBossName(void) { gStringVar1[0] = EOS; }
const u8 *GetBossMatchCallName(u32 boss) { return gText_ExpandedPlaceholder_Empty; }
void BufferBossMatchCallText(u32 boss, u8 *dest) { dest[0] = EOS; }

#endif
