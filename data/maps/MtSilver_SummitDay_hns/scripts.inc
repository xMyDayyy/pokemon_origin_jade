MtSilver_SummitDay_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtSilver_SummitDay_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MtSilver_SummitDay_OnFrame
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
	end

MtSilver_SummitDay_EventScript_SetNight::
	setmaplayoutindex LAYOUT_MT_SILVER_SUMMIT_NIGHT_HNS
	return

MtSilver_SummitDay_EventScript_SetDay::
	setmaplayoutindex LAYOUT_MT_SILVER_SUMMIT_DAY_HNS
	return

@ Origin Jade: Silver waits on the summit instead of Red, all six at level 100
@ (TRAINER_RIVAL_*_6_HNS, unused HnS slots). His win still sets FLAG_DEFEATED_RED.
MtSilver_SummitDay_EventScript_Silver::
	lock
	faceplayer
	playbgm MUS_HG_ENCOUNTER_RIVAL, FALSE
	msgbox MtSilver_SummitDay_Text_SilverIntro, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_JOHTO_STARTER_MON, 0, MtSilver_SummitDay_EventScript_SilverCyndaquil
	call_if_eq VAR_JOHTO_STARTER_MON, 1, MtSilver_SummitDay_EventScript_SilverTotodile
	call_if_eq VAR_JOHTO_STARTER_MON, 2, MtSilver_SummitDay_EventScript_SilverChikorita
	goto MtSilver_SummitDay_EventScript_SilverOnDefeat

MtSilver_SummitDay_EventScript_SilverCyndaquil::
	trainerbattle_no_intro TRAINER_RIVAL_CYNDAQUIL_6_HNS, MtSilver_SummitDay_Text_SilverBeaten
	return

MtSilver_SummitDay_EventScript_SilverTotodile::
	trainerbattle_no_intro TRAINER_RIVAL_TOTODILE_6_HNS, MtSilver_SummitDay_Text_SilverBeaten
	return

MtSilver_SummitDay_EventScript_SilverChikorita::
	trainerbattle_no_intro TRAINER_RIVAL_CHIKORITA_6_HNS, MtSilver_SummitDay_Text_SilverBeaten
	return

MtSilver_SummitDay_EventScript_SilverOnDefeat::
	playse SE_M_BLIZZARD
	@ Origin Jade: afterwards the player wakes up in their room in Pallet Town, without credits,
	@ as after every Johto title.
	setrespawn HEAL_LOCATION_PALLET_TOWN_PLAYERS_ROOM
	msgbox MtSilver_SummitDay_Text_SilverAfter, MSGBOX_DEFAULT
	special GivePartyMonLandRibbon
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_HIDE_MTSILVER_RED
	removeobject LOCALID_MTSILVER_SILVER
	fadescreenswapbuffers FADE_FROM_BLACK
	delay 180
	fadescreenspeed FADE_TO_BLACK, 24
	@ Unlocks the stronger Elite Four rematches, as Red did before.
	setflag FLAG_DEFEATED_RED
	clearflag FLAG_HIDE_MTSILVER_RED
	special GameClearNoCredits
	waitstate
	releaseall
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
