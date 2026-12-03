MeteorFalls_StevensCave_MapScripts::
	.byte 0

@ Origin Jade: after every win Steven rests until his call (BOSS_REMATCH_STEVEN,
@ src/boss_rematch_oj.c).
MeteorFalls_StevensCave_EventScript_Steven::
	lock
	setvar VAR_0x8004, BOSS_REMATCH_STEVEN
	specialvar VAR_RESULT, IsBossRematchReady
	goto_if_eq VAR_RESULT, FALSE, MeteorFalls_StevensCave_EventScript_StevenResting
	goto_if_set FLAG_DEFEATED_METEOR_FALLS_STEVEN, MeteorFalls_StevensCave_EventScript_Defeated
	waitse
	playse SE_PIN
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STEVEN, MeteorFalls_StevensCave_Text_StevenDefeat
	setvar VAR_0x8004, BOSS_REMATCH_STEVEN
	special StartBossRematchCooldown
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	msgbox MeteorFalls_StevensCave_Text_StevenWillCall, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_METEOR_FALLS_STEVEN
	@ Steven is in the PokeCom since Hoenn's story, a save without him gets him now.
	goto_if_set FLAG_REGISTERED_STEVEN_POKENAV, MeteorFalls_StevensCave_EventScript_StevenDone
	setvar VAR_0x8004, BOSS_REMATCH_STEVEN
	call Common_EventScript_RegisterBoss
	setflag FLAG_REGISTERED_STEVEN_POKENAV
MeteorFalls_StevensCave_EventScript_StevenDone::
	release
	end

@ Origin Jade: Steven offers a rematch after every win. A save that beat his old
@ team before the update gets the new team this way.
MeteorFalls_StevensCave_EventScript_Defeated::
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_StevenAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MeteorFalls_StevensCave_EventScript_StevenDeclined
	closemessage
	trainerbattle_no_intro TRAINER_STEVEN, MeteorFalls_StevensCave_Text_StevenDefeat
	setvar VAR_0x8004, BOSS_REMATCH_STEVEN
	special StartBossRematchCooldown
	msgbox MeteorFalls_StevensCave_Text_StevenAgainPostBattle, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_EventScript_StevenResting::
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_StevenResting, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_EventScript_StevenDeclined::
	msgbox MeteorFalls_StevensCave_Text_StevenDeclined, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst:
#if GERMAN
	.string "Troy: Oh, wow, {PLAYER}{KUN}!\n"
	.string "Ich bin erstaunt, dass du mich gefunden\l"
	.string "hast!\p"
	.string "Du, äh… denkst bestimmt, ich bin nur\n"
	.string "verrückt nach Steinen, nicht wahr?\p"
	.string "Nein, das tust du bestimmt nicht.\p"
	.string "Wir haben ja schon als Team im Moosbach\n"
	.string "City Raumfahrtzentrum gekämpft.\p"
	.string "Da hast du bestimmt einen Eindruck\n"
	.string "davon gewonnen, wie gut ich bin.\p"
	.string "Okay, {PLAYER}{KUN}, wenn du dich\n"
	.string "auf eine ernsthafte Herausforderung\l"
	.string "einlässt, sei auf das Schlimmste\l"
	.string "gefasst!$"
#else
	.string "STEVEN: Oh, wow, {PLAYER}{KUN}.\n"
	.string "I'm amazed you knew where to find me.\p"
	.string "Do you, uh…maybe think of me as\n"
	.string "just a rock maniac?\p"
	.string "No, that can't be right.\p"
	.string "We battled alongside each other at\n"
	.string "the MOSSDEEP SPACE CENTER.\p"
	.string "You should have a very good idea\n"
	.string "about how good I am.\p"
	.string "Okay, {PLAYER}{KUN}, if you're going to mount\n"
	.string "a serious challenge, expect the worst!$"
#endif

MeteorFalls_StevensCave_Text_StevenDefeat:
#if GERMAN
	.string "Du…\p"
	.string "Ich wusste, dass du stark bist.\n"
	.string "So stark wusste ich nicht.$"
#else
	.string "You…\p"
	.string "I knew you were strong.\n"
	.string "I didn't know you were this strong.$"
#endif

MeteorFalls_StevensCave_Text_MyPredictionCameTrue:
#if GERMAN
	.string "Troy: Aber, wenn ich es recht bedenke…\p"
	.string "Schon als ich dich das erste Mal\n"
	.string "kämpfen gesehen habe, wusste ich,\l"
	.string "dass du einmal Großes erreichen\l"
	.string "wirst.\p"
	.string "Und mein Gefühl trügt mich nie!\p"
	.string "Wohin wird dein Weg dich jetzt führen?\p"
	.string "… … … … …\n"
	.string "…\l"
	.string "… … … … …\l"
	.string "…\p"
	.string "Hähähähä, das kann selbst ich dir\n"
	.string "nicht sagen.$"
#else
	.string "STEVEN: Come to think of it…\p"
	.string "The first time I ever saw you battle,\n"
	.string "I knew you'd achieve great things.\p"
	.string "My predictions usually come true.\p"
	.string "And where will you go from here?\p"
	.string "… … … … … …\n"
	.string "… … … … … …\p"
	.string "Fufufu, even I couldn't tell you that.$"
#endif

MeteorFalls_StevensCave_Text_StevenAgain:
#if GERMAN
	.string "Troy: {PLAYER}{KUN}! Mein Team ist\n"
	.string "stärker als je zuvor.\p"
	.string "Wollen wir noch einmal kämpfen?$"
#else
	.string "STEVEN: {PLAYER}{KUN}! My team is\n"
	.string "stronger than ever.\p"
	.string "Shall we battle once more?$"
#endif

MeteorFalls_StevensCave_Text_StevenDeclined:
#if GERMAN
	.string "Troy: Verstehe. Wenn du so weit bist,\n"
	.string "findest du mich hier.$"
#else
	.string "STEVEN: I see. When you're ready,\n"
	.string "you know where to find me.$"
#endif

MeteorFalls_StevensCave_Text_StevenAgainPostBattle:
#if GERMAN
	.string "Troy: Großartig! Du wirst immer\n"
	.string "noch stärker.\p"
	.string "Mein Team und ich trainieren weiter.\n"
	.string "Ich rufe dich an!$"
#else
	.string "STEVEN: Amazing! You just keep\n"
	.string "getting stronger.\p"
	.string "My team and I will keep training.\n"
	.string "I'll give you a call!$"
#endif

MeteorFalls_StevensCave_Text_StevenWillCall:
#if GERMAN
	.string "Troy: Mein Team braucht jetzt etwas\n"
	.string "Ruhe.\p"
	.string "Ich rufe dich an, wenn wir wieder\n"
	.string "bereit sind. Dann kämpfen wir noch\l"
	.string "einmal!$"
#else
	.string "STEVEN: My team needs some rest now.\p"
	.string "I'll call you once we're ready again.\n"
	.string "Then let's battle once more!$"
#endif

MeteorFalls_StevensCave_Text_StevenResting:
#if GERMAN
	.string "Troy: Mein Team erholt sich noch\n"
	.string "von unserem Kampf.\p"
	.string "Ich rufe dich an, wenn wir\n"
	.string "bereit sind.$"
#else
	.string "STEVEN: My team is still recovering\n"
	.string "from our battle.\p"
	.string "I'll call you once we're ready.$"
#endif
