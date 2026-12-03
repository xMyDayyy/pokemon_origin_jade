#ifndef GUARD_BOSS_REMATCH_OJ_H
#define GUARD_BOSS_REMATCH_OJ_H

// Rematch pause of Blue, Silver and Steven (src/boss_rematch_oj.c).
bool16 IsBossRematchReady(void);            // Special: id in VAR_0x8004; result returned and in VAR_RESULT
void StartBossRematchCooldown(void);        // Special: id in VAR_0x8004, right after a won battle
void UpdateBossRematchCooldowns(u16 days);
bool32 ShouldDoBossRematchCall(void);
void BufferBossName(void);                  // Special: name of the boss in VAR_0x8004 into STR_VAR_1
const u8 *GetBossMatchCallName(u32 boss);   // PokeCom list name of Blue or Silver
void BufferBossMatchCallText(u32 boss, u8 *dest); // PokeCom call after the first win

#endif // GUARD_BOSS_REMATCH_OJ_H
