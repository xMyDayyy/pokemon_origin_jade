#ifndef GUARD_BOSS_REMATCH_OJ_H
#define GUARD_BOSS_REMATCH_OJ_H

// Rematch pause of Blue, Silver and Steven (src/boss_rematch_oj.c).
bool16 IsBossRematchReady(void);            // Special: id in VAR_0x8004; result returned and in VAR_RESULT
void StartBossRematchCooldown(void);        // Special: id in VAR_0x8004, right after a won battle
void UpdateBossRematchCooldowns(u16 days);
bool32 ShouldDoBossRematchCall(void);

#endif // GUARD_BOSS_REMATCH_OJ_H
