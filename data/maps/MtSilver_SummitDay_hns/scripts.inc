MtSilver_SummitDay_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtSilver_SummitDay_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MtSilver_SummitDay_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, MtSilver_SummitDay_OnResume
	.byte 0

MtSilver_SummitDay_OnFrame::
	map_script_2 VAR_TEMP_MTSILVER_RESUME_BLIZZARD_SE, 0, MtSilver_SummitDay_Blizzard
	.2byte 0

MtSilver_SummitDay_Blizzard::
	playse SE_M_BLIZZARD
	setvar VAR_TEMP_MTSILVER_RESUME_BLIZZARD_SE, 1
	end

MtSilver_SummitDay_OnTransition:
	setescapewarp MAP_MT_SILVER_OUTSIDE_HNS, 17, 8
	call_if_set FLAG_DAY_POKEMON, MtSilver_SummitDay_EventScript_SetNight
	call_if_unset FLAG_DAY_POKEMON, MtSilver_SummitDay_EventScript_SetDay
	@ Origin Jade: Silver waits on the summit only after the Hoenn title, like Blue's
	@ final battle. Mt. Silver itself still opens with the Johto title.
	call_if_unset FLAG_IS_HOENN_CHAMPION, MtSilver_SummitDay_EventScript_HideSilver
	call_if_set FLAG_IS_HOENN_CHAMPION, MtSilver_SummitDay_EventScript_ShowSilver
	end

@ A save made on the summit before the Hoenn title keeps its loaded objects.
MtSilver_SummitDay_OnResume:
	call_if_unset FLAG_IS_HOENN_CHAMPION, MtSilver_SummitDay_EventScript_RemoveSilver
	end

MtSilver_SummitDay_EventScript_HideSilver::
	setflag FLAG_HIDE_MTSILVER_RED
	return

MtSilver_SummitDay_EventScript_ShowSilver::
	clearflag FLAG_HIDE_MTSILVER_RED
	return

MtSilver_SummitDay_EventScript_RemoveSilver::
	setflag FLAG_HIDE_MTSILVER_RED
	removeobject LOCALID_MTSILVER_SILVER
	return

MtSilver_SummitDay_EventScript_SetNight::
	setmaplayoutindex LAYOUT_MT_SILVER_SUMMIT_NIGHT_HNS
	return

MtSilver_SummitDay_EventScript_SetDay::
	setmaplayoutindex LAYOUT_MT_SILVER_SUMMIT_DAY_HNS
	return

@ Origin Jade: Silver waits on the summit instead of Red, all six at level 100.
@ One fixed team for every starter in TRAINER_RIVAL_CHIKORITA_6_HNS (unused HnS slot).
@ After every win he rests until his call (BOSS_REMATCH_SILVER, src/boss_rematch_oj.c),
@ then he asks for a rematch. Every win ends on the summit, no Hall of
@ Fame (it only follows the league titles). The win still sets FLAG_DEFEATED_RED, which
@ nothing waits for any more. The other two slots count as a win too, test builds used them.
MtSilver_SummitDay_EventScript_Silver::
	lock
	faceplayer
	setvar VAR_0x8004, BOSS_REMATCH_SILVER
	specialvar VAR_RESULT, IsBossRematchReady
	goto_if_eq VAR_RESULT, FALSE, MtSilver_SummitDay_EventScript_SilverResting
	goto_if_defeated TRAINER_RIVAL_CHIKORITA_6_HNS, MtSilver_SummitDay_EventScript_SilverAgain
	goto_if_defeated TRAINER_RIVAL_CYNDAQUIL_6_HNS, MtSilver_SummitDay_EventScript_SilverAgain
	goto_if_defeated TRAINER_RIVAL_TOTODILE_6_HNS, MtSilver_SummitDay_EventScript_SilverAgain
	playbgm MUS_HG_ENCOUNTER_RIVAL, FALSE
	msgbox MtSilver_SummitDay_Text_SilverIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_RIVAL_CHIKORITA_6_HNS, MtSilver_SummitDay_Text_SilverBeaten
	special GivePartyMonLandRibbon
	goto MtSilver_SummitDay_EventScript_SilverOnDefeat

@ Rematch: same team.
MtSilver_SummitDay_EventScript_SilverAgain::
	playbgm MUS_HG_ENCOUNTER_RIVAL, FALSE
	msgbox MtSilver_SummitDay_Text_SilverAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtSilver_SummitDay_EventScript_SilverDeclined
	closemessage
	trainerbattle_no_intro TRAINER_RIVAL_CHIKORITA_6_HNS, MtSilver_SummitDay_Text_SilverBeaten
MtSilver_SummitDay_EventScript_SilverOnDefeat::
	setvar VAR_0x8004, BOSS_REMATCH_SILVER
	special StartBossRematchCooldown
	msgbox MtSilver_SummitDay_Text_SilverAfter, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_RED
	release
	end

MtSilver_SummitDay_EventScript_SilverResting::
	msgbox MtSilver_SummitDay_Text_SilverResting, MSGBOX_DEFAULT
	release
	end

MtSilver_SummitDay_EventScript_SilverDeclined::
	msgbox MtSilver_SummitDay_Text_SilverDeclined, MSGBOX_DEFAULT
	fadedefaultbgm
	release
	end

MtSilver_SummitDay_Text_SilverIntro:
#if GERMAN
	.string "…Du bist also gekommen, {PLAYER}.\p"
	.string "Hier oben habe ich trainiert, wo nur\n"
	.string "die Stärksten bestehen.\p"
	.string "Meine Pokémon und ich halten nichts\n"
	.string "mehr zurück.\p"
	.string "Das ist unser letzter Kampf!$"
#else
	.string "…So you came, {PLAYER}.\p"
	.string "I've been training up here, where\n"
	.string "only the strongest can last.\p"
	.string "My POKéMON and I aren't holding\n"
	.string "anything back.\p"
	.string "This is our final battle!$"
#endif

MtSilver_SummitDay_Text_SilverAgain:
#if GERMAN
	.string "…Du bist wieder da, {PLAYER}.\p"
	.string "Ich habe weiter trainiert.\n"
	.string "Kämpfst du noch einmal gegen mich?$"
#else
	.string "…You came back, {PLAYER}.\p"
	.string "I've kept on training.\n"
	.string "Will you battle me again?$"
#endif

MtSilver_SummitDay_Text_SilverResting:
#if GERMAN
	.string "…Ich bin noch nicht so weit.\p"
	.string "Lass mich trainieren. Ich melde\n"
	.string "mich, wenn ich bereit bin.$"
#else
	.string "…I'm not ready yet.\p"
	.string "Let me train. I'll call you when\n"
	.string "I'm ready.$"
#endif

MtSilver_SummitDay_Text_SilverDeclined:
#if GERMAN
	.string "…Pah. Dann eben nicht.\n"
	.string "Ich trainiere weiter.$"
#else
	.string "…Humph. Fine.\n"
	.string "I'll keep training.$"
#endif

MtSilver_SummitDay_Text_SilverBeaten:
#if GERMAN
	.string "…Hmpf.\n"
	.string "Du bist wirklich stark.$"
#else
	.string "…Humph.\n"
	.string "You really are strong.$"
#endif

MtSilver_SummitDay_Text_SilverAfter:
#if GERMAN
	.string "…Ich habe gelernt, meinen Pokémon\n"
	.string "zu vertrauen.\p"
	.string "Und trotzdem verliere ich gegen dich.\p"
	.string "Aber eines Tages besiege ich dich.\n"
	.string "Das schwöre ich!$"
#else
	.string "…I learned to trust my POKéMON.\p"
	.string "And I still lose to you.\p"
	.string "But one day, I'll beat you.\n"
	.string "I swear it!$"
#endif
