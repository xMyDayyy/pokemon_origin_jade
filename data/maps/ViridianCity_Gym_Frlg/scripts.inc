ViridianCity_Gym_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianCity_Gym_OnTransition
	.byte 0

@ Origin Jade: Giovanni's gym as in FireRed. After his battle and HM06 the gym is
@ closed until the Hoenn title (door in Viridian City), then Blue leads it alone and
@ offers only his final battle. FLAG_TEMP_1 hides Blue outside that state.
ViridianCity_Gym_OnTransition::
	call ViridianCity_EventScript_GetGymState
	goto_if_eq VAR_RESULT, 2, ViridianCity_Gym_EventScript_SetBlueLeader
	setflag FLAG_TEMP_1
	end

@ One-man gym from HnS (LAYOUT_VIRIDIAN_CITY_GYM_BLUE, same door and statue spots as
@ the FireRed layout). FLAG_TEMP_2 hides the trainers and the gym guide, Blue stands
@ on the leader's platform facing the door.
ViridianCity_Gym_EventScript_SetBlueLeader::
	setmaplayoutindex LAYOUT_VIRIDIAN_CITY_GYM_BLUE
	setflag FLAG_TEMP_2
	setflag FLAG_HIDE_VIRIDIAN_GIOVANNI
	setobjectxyperm LOCALID_VIRIDIAN_GYM_BLUE, 17, 4
	end

@ Blue: final battle after the Hoenn title (TRAINER_BLUE_FINAL_HNS, fixed level 100),
@ TM Trick Room after the first win. His old gym battle and rematches are gone.
@ After every win he rests until his call (BOSS_REMATCH_BLUE, src/boss_rematch_oj.c).
ViridianCity_Gym_EventScript_BlueLeader::
	lock
	faceplayer
	@ Only a save made inside the gym before this version can meet him earlier.
	goto_if_unset FLAG_IS_HOENN_CHAMPION, ViridianCity_Gym_EventScript_BlueClosed
	goto_if_unset FLAG_GOT_TM_TRICK_ROOM_FROM_BLUE, ViridianCity_Gym_EventScript_BlueTryGiveTM
ViridianCity_Gym_EventScript_BlueFinal::
	setvar VAR_0x8004, BOSS_REMATCH_BLUE
	specialvar VAR_RESULT, IsBossRematchReady
	goto_if_eq VAR_RESULT, FALSE, ViridianCity_Gym_EventScript_BlueResting
	goto_if_defeated TRAINER_BLUE_FINAL_HNS, ViridianCity_Gym_EventScript_BlueFinalAgain
	msgbox ViridianCity_Gym_Text_BlueFinal, MSGBOX_YESNO
	goto ViridianCity_Gym_EventScript_BlueFinalBattle

ViridianCity_Gym_EventScript_BlueFinalAgain::
	msgbox ViridianCity_Gym_Text_BlueFinalAgain, MSGBOX_YESNO
ViridianCity_Gym_EventScript_BlueFinalBattle::
	goto_if_eq VAR_RESULT, NO, JohtoGym_EventScript_RematchDeclined
	closemessage
	trainerbattle_no_intro TRAINER_BLUE_FINAL_HNS, ViridianCity_Gym_Text_BlueFinalDefeat
	setvar VAR_0x8004, BOSS_REMATCH_BLUE
	special StartBossRematchCooldown
	msgbox ViridianCity_Gym_Text_BlueFinalPostBattle, MSGBOX_DEFAULT
	goto_if_unset FLAG_GOT_TM_TRICK_ROOM_FROM_BLUE, ViridianCity_Gym_EventScript_BlueFirstWin
	release
	end

@ Only the first win comes here without the TM: Blue gives his number (the PokeCom entry
@ follows his trainer flag, sBlueMatchCallHeader) and then the TM.
ViridianCity_Gym_EventScript_BlueFirstWin::
	msgbox ViridianCity_Gym_Text_BlueGiveNumber, MSGBOX_DEFAULT
	setvar VAR_0x8004, BOSS_REMATCH_BLUE
	call Common_EventScript_RegisterBoss
	goto ViridianCity_Gym_EventScript_BlueGiveTM

@ The TM waits for the first win; a full bag gets it on the next talk.
ViridianCity_Gym_EventScript_BlueTryGiveTM::
	goto_if_not_defeated TRAINER_BLUE_FINAL_HNS, ViridianCity_Gym_EventScript_BlueFinal
ViridianCity_Gym_EventScript_BlueGiveTM::
	msgbox ViridianCity_Gym_Text_BlueGiveTM, MSGBOX_DEFAULT
	checkitemspace ITEM_TM_TRICK_ROOM
	goto_if_eq VAR_RESULT, FALSE, ViridianCity_Gym_EventScript_BlueNoRoomForTM
	giveitem ITEM_TM_TRICK_ROOM
	setflag FLAG_GOT_TM_TRICK_ROOM_FROM_BLUE
	msgbox ViridianCity_Gym_Text_BlueExplainTM, MSGBOX_DEFAULT
	release
	end

ViridianCity_Gym_EventScript_BlueNoRoomForTM::
	msgbox ViridianCity_Gym_Text_YouDoNotHaveSpace, MSGBOX_DEFAULT
	release
	end

ViridianCity_Gym_EventScript_BlueResting::
	msgbox ViridianCity_Gym_Text_BlueResting, MSGBOX_DEFAULT
	release
	end

ViridianCity_Gym_EventScript_BlueClosed::
	msgbox ViridianCity_Gym_Text_BlueClosed, MSGBOX_DEFAULT
	release
	end

@ The hidden Macho Brace lies on Giovanni's spot (2, 2), outside Blue's layout. In Blue's
@ layout it waits in the right alcove (22, 9, outside the FireRed layout) with the same
@ flag, as a sign event so the flag stays unique to one hidden item.
ViridianCity_Gym_EventScript_MachoBraceBlue::
	goto_if_unset FLAG_HIDDEN_ITEM_VIRIDIAN_CITY_GYM_MACHO_BRACE, ViridianCity_Gym_EventScript_FindMachoBraceBlue
	end

ViridianCity_Gym_EventScript_FindMachoBraceBlue::
	setvar VAR_0x8004, FLAG_HIDDEN_ITEM_VIRIDIAN_CITY_GYM_MACHO_BRACE
	setvar VAR_0x8005, ITEM_MACHO_BRACE
	setvar VAR_0x8009, 1
	goto EventScript_HiddenItemScript

ViridianCity_Gym_EventScript_Giovanni::
	famechecker FAMECHECKER_GIOVANNI, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	trainerbattle_single TRAINER_LEADER_GIOVANNI, ViridianCity_Gym_Text_GiovanniIntro, ViridianCity_Gym_Text_GiovanniDefeat, ViridianCity_Gym_EventScript_DefeatedGiovanni, NO_MUSIC
	goto_if_unset FLAG_GOT_TM26_FROM_GIOVANNI, ViridianCity_Gym_EventScript_GiveRockSmash
	msgbox ViridianCity_Gym_Text_GiovanniPostBattle
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_VIRIDIAN_GIOVANNI
	fadescreen FADE_FROM_BLACK
	release
	end

ViridianCity_Gym_EventScript_DefeatedGiovanni::
	famechecker FAMECHECKER_GIOVANNI, 3
	setflag FLAG_HIDE_MISC_KANTO_ROCKETS
	setflag FLAG_DEFEATED_LEADER_GIOVANNI
	setflag FLAG_BADGE08_GET
	setvar VAR_MAP_SCENE_ROUTE22, 3
	set_gym_trainers_frlg 8
	goto ViridianCity_Gym_EventScript_GiveRockSmash
	end

@ Origin Jade: HM Rock Smash instead of TM26. FLAG_GOT_TM26_FROM_GIOVANNI
@ marks it as received.
ViridianCity_Gym_EventScript_GiveRockSmash::
	msgbox ViridianCity_Gym_Text_ExplainEarthBadgeTakeThis
	checkitemspace ITEM_HM_ROCK_SMASH
	goto_if_eq VAR_RESULT, FALSE, ViridianCity_Gym_EventScript_NoRoomForRockSmash
	giveitem_msg ViridianCity_Gym_Text_ReceivedRockSmashFromGiovanni, ITEM_HM_ROCK_SMASH
	setflag FLAG_GOT_TM26_FROM_GIOVANNI
	msgbox ViridianCity_Gym_Text_ExplainRockSmash
	release
	end

ViridianCity_Gym_EventScript_NoRoomForRockSmash::
	msgbox ViridianCity_Gym_Text_YouDoNotHaveSpace
	release
	end

ViridianCity_Gym_EventScript_Jason::
	trainerbattle_single TRAINER_TAMER_JASON, ViridianCity_Gym_Text_JasonIntro, ViridianCity_Gym_Text_JasonDefeat
	msgbox ViridianCity_Gym_Text_JasonPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Cole::
	trainerbattle_single TRAINER_TAMER_COLE, ViridianCity_Gym_Text_ColeIntro, ViridianCity_Gym_Text_ColeDefeat
	msgbox ViridianCity_Gym_Text_ColePostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Atsushi::
	trainerbattle_single TRAINER_BLACK_BELT_ATSUSHI, ViridianCity_Gym_Text_AtsushiIntro, ViridianCity_Gym_Text_AtsushiDefeat
	msgbox ViridianCity_Gym_Text_AtsushiPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Kiyo::
	trainerbattle_single TRAINER_BLACK_BELT_KIYO, ViridianCity_Gym_Text_KiyoIntro, ViridianCity_Gym_Text_KiyoDefeat
	msgbox ViridianCity_Gym_Text_KiyoPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Takashi::
	trainerbattle_single TRAINER_BLACK_BELT_TAKASHI, ViridianCity_Gym_Text_TakashiIntro, ViridianCity_Gym_Text_TakashiDefeat
	msgbox ViridianCity_Gym_Text_TakashiPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Samuel::
	trainerbattle_single TRAINER_COOLTRAINER_SAMUEL, ViridianCity_Gym_Text_SamuelIntro, ViridianCity_Gym_Text_SamuelDefeat
	msgbox ViridianCity_Gym_Text_SamuelPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Yuji::
	trainerbattle_single TRAINER_COOLTRAINER_YUJI, ViridianCity_Gym_Text_YujiIntro, ViridianCity_Gym_Text_YujiDefeat
	msgbox ViridianCity_Gym_Text_YujiPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Warren::
	trainerbattle_single TRAINER_COOLTRAINER_WARREN, ViridianCity_Gym_Text_WarrenIntro, ViridianCity_Gym_Text_WarrenDefeat
	msgbox ViridianCity_Gym_Text_WarrenPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_LEADER_GIOVANNI, ViridianCity_Gym_EventScript_GymGuyPostVictory
	msgbox ViridianCity_Gym_Text_GymGuyAdvice
	release
	end

ViridianCity_Gym_EventScript_GymGuyPostVictory::
	famechecker FAMECHECKER_GIOVANNI, 4
	msgbox ViridianCity_Gym_Text_GymGuyPostVictory
	release
	end

ViridianCity_Gym_EventScript_GymStatue::
	lockall
	call ViridianCity_EventScript_GetGymState
	goto_if_eq VAR_RESULT, 2, ViridianCity_Gym_EventScript_GymStatueBlue
	goto_if_set FLAG_BADGE08_GET, ViridianCity_Gym_EventScript_GymStatuePostVictory
	msgbox ViridianCity_Gym_Text_GymStatue
	releaseall
	end

ViridianCity_Gym_EventScript_GymStatuePostVictory::
	msgbox ViridianCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

ViridianCity_Gym_EventScript_GymStatueBlue::
	msgbox ViridianCity_Gym_Text_GymStatueBlue
	releaseall
	end

ViridianCity_Gym_Text_GiovanniIntro::
#if GERMAN
	.string "{PLAY_BGM}{MUS_RG_ENCOUNTER_ROCKET}Haha! Willkommen in meinem\n"
	.string "Geheimversteck!\p"
	.string "Hier wollte ich das Team Rocket\n"
	.string "wiederauferstehen lassen!\p"
	.string "Aber du hast mich schon wieder\n"
	.string "aufgespürt! Also gut! Dieses Mal kenne\l"
	.string "ich keine Gnade!\p"
	.string "Ich, Giovanni, der größte aller\n"
	.string "Trainer, fordere Revanche!$"
#else
	.string "Fwahahaha!\n"
	.string "Welcome to my hideout!\p"
	.string "It shall be so until I can restore\n"
	.string "TEAM ROCKET to its former glory.\p"
	.string "But, you have found me again.\n"
	.string "So be it.\l"
	.string "This time, I'm not holding back!\p"
	.string "Once more, you shall face\n"
	.string "GIOVANNI, the greatest TRAINER!{PLAY_BGM}{MUS_RG_ENCOUNTER_ROCKET}$"
#endif

ViridianCity_Gym_Text_GiovanniDefeat::
#if GERMAN
	.string "Ha!\n"
	.string "Der Kampf war hart, aber fair!\l"
	.string "Du hast gewonnen!\p"
	.string "Nimm bitte den Erdorden zum\n"
	.string "Zeichen meiner Anerkennung!\l"
	.string "{PAUSE_MUSIC}{PLAY_BGM}{MUS_OBTAIN_BADGE}{PAUSE 0xFE}{PAUSE 0x56}{RESUME_MUSIC}$"
#else
	.string "Ha!\n"
	.string "That was a truly intense fight.\l"
	.string "You have won!\p"
	.string "As proof, here is the EARTHBADGE!\n"
	.string "{PAUSE_MUSIC}{PLAY_BGM}{MUS_OBTAIN_BADGE}{PAUSE 0xFE}{PAUSE 0x56}{RESUME_MUSIC}$"
#endif

ViridianCity_Gym_Text_GiovanniPostBattle::
#if GERMAN
	.string "Ich habe meinen Meister gefunden!\n"
	.string "Meine Taten waren schlecht...\l"
	.string "Ich löse das Team Rocket auf!\p"
	.string "Von nun an widme ich mein Leben\n"
	.string "dem Studium der Pokémon!\p"
	.string "Vielleicht sehen wir uns eines\n"
	.string "Tages wieder! Lebe wohl!$"
#else
	.string "Having lost in this fashion, \n"
	.string "I can't face my followers.\l"
	.string "I have betrayed their trust.\p"
	.string "As of today, TEAM ROCKET is\n"
	.string "finished forever!\p"
	.string "As for myself, I shall dedicate\n"
	.string "my life to training again.\p"
	.string "Let us meet again someday!\n"
	.string "Farewell!$"
#endif

ViridianCity_Gym_Text_ExplainEarthBadgeTakeThis::
#if GERMAN
	.string "Mit dem Erdorden gehorchen dir\n"
	.string "getauschte Pokémon bis Level 50!\p"
	.string "Er stellt den Beweis deines Könnens\n"
	.string "als Pokémon Trainer dar!\p"
	.string "Außerdem gewährt er dir den Zugang\n"
	.string "zur Pokémon Liga!\p"
	.string "Du hast meinen Traum vom Wiederaufbau\n"
	.string "von Team Rocket zertrümmert.\p"
	.string "Nimm also das hier. Es ist keine TM.\n"
	.string "Es passt einfach besser zu dir.$"
#else
	.string "The EARTHBADGE makes traded\n"
	.string "POKéMON up to Lv. 50 obey.\p"
	.string "It is evidence of your mastery as\n"
	.string "a POKéMON TRAINER.\p"
	.string "With it, you can challenge the\n"
	.string "POKéMON LEAGUE.\p"
	.string "You have smashed my dream of\n"
	.string "rebuilding TEAM ROCKET.\p"
	.string "So take this. It is not a TM.\n"
	.string "It simply suits you better.$"
#endif

ViridianCity_Gym_Text_ReceivedRockSmashFromGiovanni::
#if GERMAN
	.string "{PLAYER} erhält VM06!$"
#else
	.string "{PLAYER} received HM06\n"
	.string "from GIOVANNI.$"
#endif

ViridianCity_Gym_Text_ExplainRockSmash::
#if GERMAN
	.string "VM06 ist Zertrümmerer.\p"
	.string "Sie zerschlägt Felsen, die anderen\n"
	.string "im Weg stehen.\p"
	.string "Ich habe sie hier gebraucht, als ich\n"
	.string "noch Arenaleiter war. Jetzt brauche\l"
	.string "ich sie nicht mehr.$"
#else
	.string "HM06 contains ROCK SMASH.\p"
	.string "It shatters the rocks that stand in\n"
	.string "other people's way.\p"
	.string "I needed it when I ran the GYM here.\n"
	.string "I have no use for it anymore.$"
#endif

ViridianCity_Gym_Text_YouDoNotHaveSpace::
#if GERMAN
	.string "Du kannst keine weiteren Items mehr\n"
	.string "tragen!$"
#else
	.string "You do not have space for this!$"
#endif

ViridianCity_Gym_Text_YujiIntro::
#if GERMAN
	.string "Hehe!\n"
	.string "So langsam geht dir die Luft aus!$"
#else
	.string "Heh!\n"
	.string "You must be running out of steam\l"
	.string "by now!$"
#endif

ViridianCity_Gym_Text_YujiDefeat::
#if GERMAN
	.string "Mir gehen die Pokémon aus!!!$"
#else
	.string "I ran out of gas!$"
#endif

ViridianCity_Gym_Text_YujiPostBattle::
#if GERMAN
	.string "Du musst stark sein, um unserem\n"
	.string "Arenaleiter entgegenzutreten!$"
#else
	.string "You'll need power to keep up with\n"
	.string "our GYM LEADER.$"
#endif

ViridianCity_Gym_Text_AtsushiIntro::
#if GERMAN
	.string "Kiai! Mit diesem Kampfschrei mobilisiere\n"
	.string "ich meine Kräfte!$"
#else
	.string "Rrrroar!\n"
	.string "I'm working myself into a rage!$"
#endif

ViridianCity_Gym_Text_AtsushiDefeat::
#if GERMAN
	.string "Meister, verzeihe er mir!$"
#else
	.string "Wargh!$"
#endif

ViridianCity_Gym_Text_AtsushiPostBattle::
#if GERMAN
	.string "Ich bin deiner Gnade unwürdig!$"
#else
	.string "I'm still not worthy!$"
#endif

ViridianCity_Gym_Text_JasonIntro::
#if GERMAN
	.string "Ich bilde mit meinen Pokémon eine\n"
	.string "Einheit wie Yin und Yang!$"
#else
	.string "POKéMON and I, we make wonderful\n"
	.string "music together!$"
#endif

ViridianCity_Gym_Text_JasonDefeat::
#if GERMAN
	.string "Deine Pokémon harmonieren gut mit\n"
	.string "dir!$"
#else
	.string "You are in perfect harmony!$"
#endif

ViridianCity_Gym_Text_JasonPostBattle::
#if GERMAN
	.string "Kennst du die Identität unseres\n"
	.string "Arenaleiters?$"
#else
	.string "Do you know the identity of our\n"
	.string "GYM LEADER?$"
#endif

ViridianCity_Gym_Text_KiyoIntro::
#if GERMAN
	.string "Karate ist die Königsdisziplin des\n"
	.string "Kampfsports!$"
#else
	.string "Karate is the ultimate form of\n"
	.string "martial arts!$"
#endif

ViridianCity_Gym_Text_KiyoDefeat::
#if GERMAN
	.string "Ahh!$"
#else
	.string "Aiyah!$"
#endif

ViridianCity_Gym_Text_KiyoPostBattle::
#if GERMAN
	.string "Ach, wären meine Pokémon doch\n"
	.string "auch so starke Karateka wie ich!$"
#else
	.string "If my POKéMON were as good at\n"
	.string "karate as I…$"
#endif

ViridianCity_Gym_Text_WarrenIntro::
#if GERMAN
	.string "Der Stil zeichnet einen großen\n"
	.string "Kämpfer aus!$"
#else
	.string "The truly talented win with style.$"
#endif

ViridianCity_Gym_Text_WarrenDefeat::
#if GERMAN
	.string "Ich habe den Halt verloren!$"
#else
	.string "I lost my grip!$"
#endif

ViridianCity_Gym_Text_WarrenPostBattle::
#if GERMAN
	.string "Der Meister wird mich schelten!$"
#else
	.string "The LEADER will scold me for\n"
	.string "losing this way…$"
#endif

ViridianCity_Gym_Text_TakashiIntro::
#if GERMAN
	.string "Ich bin der Karate-könig!\n"
	.string "Ich besiegle dein Schicksal!$"
#else
	.string "I'm the KARATE KING!\n"
	.string "Your fate rests with me!$"
#endif

ViridianCity_Gym_Text_TakashiDefeat::
#if GERMAN
	.string "Ahh!$"
#else
	.string "Ayah!$"
#endif

ViridianCity_Gym_Text_TakashiPostBattle::
#if GERMAN
	.string "Du willst in die Pokémon Liga? Du?\n"
	.string "Werde bloß nicht größenwahnsinnig!$"
#else
	.string "The POKéMON LEAGUE?\n"
	.string "You? Don't get cocky!$"
#endif

ViridianCity_Gym_Text_ColeIntro::
#if GERMAN
	.string "Allein mein Anblick lässt deine\n"
	.string "Pokémon schaudern!$"
#else
	.string "Your POKéMON will cower at the\n"
	.string "crack of my whip!$"
#endif

ViridianCity_Gym_Text_ColeDefeat::
#if GERMAN
	.string "Sie kringeln sich vor Lachen! Nein!$"
#else
	.string "Yowch!\n"
	.string "Whiplash!$"
#endif

ViridianCity_Gym_Text_ColePostBattle::
#if GERMAN
	.string "Moment!\n"
	.string "Ich war sorglos!$"
#else
	.string "Wait!\n"
	.string "I was just careless!$"
#endif

ViridianCity_Gym_Text_SamuelIntro::
#if GERMAN
	.string "Die Arenahalle von Vertania City war\n"
	.string "lange Zeit geschlossen, doch nun ist\l"
	.string "der Meister zurück!$"
#else
	.string "VIRIDIAN GYM was closed for a\n"
	.string "long time.\p"
	.string "But now, our LEADER is back!$"
#endif

ViridianCity_Gym_Text_SamuelDefeat::
#if GERMAN
	.string "Ich wurde besiegt?$"
#else
	.string "I was beaten?$"
#endif

ViridianCity_Gym_Text_SamuelPostBattle::
#if GERMAN
	.string "Du kannst nur in die Pokémon Liga, wenn\n"
	.string "du unseren Arenaleiter besiegst!$"
#else
	.string "You can go on to the POKéMON\n"
	.string "LEAGUE only by defeating our GYM\l"
	.string "LEADER!$"
#endif

ViridianCity_Gym_Text_GymGuyAdvice::
#if GERMAN
	.string "Heh!\n"
	.string "Warte, du Champion in spe!\p"
	.string "Nicht einmal ich kenne die Identität\n"
	.string "des Arenaleiters von Vertania City!\p"
	.string "Soweit ich weiß, ist er von allen\n"
	.string "Arenaleitern der gefährlichste!\p"
	.string "Die Trainer hier setzen gerne\n"
	.string "Boden-Pokémon ein!$"
#else
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "Even I don't know the VIRIDIAN\n"
	.string "LEADER's identity.\p"
	.string "But one thing's certain.\n"
	.string "This will be the toughest of all\l"
	.string "the GYM LEADERS.\p"
	.string "Also, I heard that the TRAINERS\n"
	.string "here like GROUND-type POKéMON.$"
#endif

ViridianCity_Gym_Text_GymGuyPostVictory::
#if GERMAN
	.string "Das gibt es nicht!\n"
	.string "Giovanni war hier Arenaleiter?$"
#else
	.string "Blow me away! GIOVANNI was the\n"
	.string "GYM LEADER of VIRIDIAN?$"
#endif

ViridianCity_Gym_Text_GymStatue::
#if GERMAN
	.string "Vertania Pokémon-Arena\n"
	.string "Leitung: ?\p"
	.string "Bisherige Sieger:\n"
	.string "{RIVAL}$"
#else
	.string "VIRIDIAN POKéMON GYM\n"
	.string "LEADER: ?\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"
#endif

ViridianCity_Gym_Text_GymStatuePlayerWon::
#if GERMAN
	.string "Vertania Pokémon-Arena\n"
	.string "Leitung: Giovanni\p"
	.string "Bisherige Sieger:\n"
	.string "{RIVAL}, {PLAYER}$"
#else
	.string "VIRIDIAN POKéMON GYM\n"
	.string "LEADER: GIOVANNI\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"
#endif




ViridianCity_Gym_Text_BlueGiveTM:
#if GERMAN
	.string "{RIVAL}: Hier, nimm das mit.$"
#else
	.string "{RIVAL}: Take this with you.$"
#endif

ViridianCity_Gym_Text_BlueExplainTM:
#if GERMAN
	.string "{RIVAL}: Das ist Bizarroraum.\p"
	.string "Damit greifen langsame Pokémon\n"
	.string "zuerst an und schnelle zuletzt.\p"
	.string "So stellst du einen Kampf völlig\n"
	.string "auf den Kopf!$"
#else
	.string "{RIVAL}: That's TRICK ROOM.\p"
	.string "Slower POKéMON move first and\n"
	.string "faster ones move last.\p"
	.string "Use it to turn a battle around!$"
#endif



ViridianCity_Gym_Text_BlueClosed:
#if GERMAN
	.string "{RIVAL}: Die Arena ist zurzeit\n"
	.string "geschlossen.\p"
	.string "Ich trainiere hier für einen ganz\n"
	.string "besonderen Kampf. Komm später wieder!$"
#else
	.string "{RIVAL}: The GYM's closed for now.\p"
	.string "I'm training here for a very special\n"
	.string "battle. Come back later!$"
#endif

ViridianCity_Gym_Text_BlueFinal:
#if GERMAN
	.string "{RIVAL}: Champ von Kanto, Johto und\n"
	.string "Hoenn… Du hast es echt geschafft.\p"
	.string "Ich habe die ganze Zeit trainiert.\n"
	.string "Mit meinem allerbesten Team.\p"
	.string "Das hier ist kein Rückkampf.\n"
	.string "Das ist unser letzter Kampf!\p"
	.string "Bist du bereit?$"
#else
	.string "{RIVAL}: CHAMPION of KANTO, JOHTO\n"
	.string "and HOENN… You really did it.\p"
	.string "I've been training this whole time.\n"
	.string "With my very best team.\p"
	.string "This isn't just a rematch.\n"
	.string "This is our final battle!\p"
	.string "Are you ready?$"
#endif

ViridianCity_Gym_Text_BlueFinalAgain:
#if GERMAN
	.string "{RIVAL}: Wieder da?\p"
	.string "Willst du noch einmal gegen mein\n"
	.string "bestes Team antreten?$"
#else
	.string "{RIVAL}: Back again?\p"
	.string "Want to take on my best team\n"
	.string "one more time?$"
#endif

ViridianCity_Gym_Text_BlueFinalDefeat:
#if GERMAN
	.string "{RIVAL}: Nein! Das kann nicht sein!\n"
	.string "Du hast mein bestes Team besiegt!$"
#else
	.string "{RIVAL}: NO! That can't be!\n"
	.string "You beat my best!$"
#endif

ViridianCity_Gym_Text_BlueFinalPostBattle:
#if GERMAN
	.string "{RIVAL}: Ha… Du bist und bleibst\n"
	.string "die Nummer eins.\p"
	.string "Ich muss mein Team neu aufstellen.\n"
	.string "Ich rufe dich an, wenn ich bereit bin!$"
#else
	.string "{RIVAL}: Heh… You're still the\n"
	.string "number one.\p"
	.string "I need to get my team back in shape.\n"
	.string "I'll call you when I'm ready!$"
#endif

ViridianCity_Gym_Text_BlueGiveNumber:
#if GERMAN
	.string "{RIVAL}: Hier, nimm meine Nummer.\n"
	.string "So erreiche ich dich überall!$"
#else
	.string "{RIVAL}: Here, take my number.\n"
	.string "That way I can reach you anywhere!$"
#endif

ViridianCity_Gym_Text_BlueResting:
#if GERMAN
	.string "{RIVAL}: Mein Team braucht noch\n"
	.string "ein bisschen Training.\p"
	.string "Ich rufe dich an, wenn wir bereit\n"
	.string "sind!$"
#else
	.string "{RIVAL}: My team still needs a bit\n"
	.string "more training.\p"
	.string "I'll call you when we're ready!$"
#endif



ViridianCity_Gym_Text_GymStatueBlue:
#if GERMAN
	.string "Vertania Pokémon-Arena\n"
	.string "Leitung: {RIVAL}\p"
	.string "Bisherige Sieger:\n"
	.string "{RIVAL}, {PLAYER}$"
#else
	.string "VIRIDIAN POKéMON GYM\n"
	.string "LEADER: {RIVAL}\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"
#endif
