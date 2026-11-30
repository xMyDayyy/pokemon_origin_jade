@ Origin Jade: the call that opens the rematch with Blue, Silver or Steven
@ (src/boss_rematch_oj.c). Started by ShouldDoBossRematchCall on an outdoor step,
@ boss in VAR_0x8004, name of Blue or Silver in STR_VAR_1.
Common_EventScript_BossRematchCall::
	lockall
	goto_if_eq VAR_0x8004, BOSS_REMATCH_SILVER, Common_EventScript_BossRematchCallSilver
	goto_if_eq VAR_0x8004, BOSS_REMATCH_STEVEN, Common_EventScript_BossRematchCallSteven
	setspeaker Common_Text_BossRematchCallerName
	pokenavcall Common_Text_BlueRematchCall
	goto Common_EventScript_BossRematchCallEnd

Common_EventScript_BossRematchCallSilver::
	setspeaker Common_Text_BossRematchCallerName
	pokenavcall Common_Text_SilverRematchCall
	goto Common_EventScript_BossRematchCallEnd

Common_EventScript_BossRematchCallSteven::
	setspeaker Common_Text_StevenRematchCallerName
	pokenavcall Common_Text_StevenRematchCall
Common_EventScript_BossRematchCallEnd::
	waitmessage
	delay 30
	closemessage
	delay 30
	releaseall
	end

Common_Text_BossRematchCallerName:
	.string "{STR_VAR_1}$"

Common_Text_StevenRematchCallerName:
#if GERMAN
	.string "Troy$"
#else
	.string "STEVEN$"
#endif

Common_Text_BlueRematchCall:
#if GERMAN
	.string "Hey, {PLAYER}! Ich bin's.\p"
	.string "Mein Team ist wieder topfit.\n"
	.string "Bist du bereit für noch einen Kampf?\p"
	.string "Komm in die Arena von Vertania City,\n"
	.string "wenn du willst!$"
#else
	.string "Hey, {PLAYER}! It's me.\p"
	.string "My team's back in top shape.\n"
	.string "Ready for another battle?\p"
	.string "Come by the VIRIDIAN GYM if you\n"
	.string "want!$"
#endif

Common_Text_SilverRematchCall:
#if GERMAN
	.string "…{PLAYER}? Ich bin's.\p"
	.string "Ich habe weiter trainiert.\n"
	.string "Kämpfst du noch einmal gegen mich?\p"
	.string "Wenn du willst, ich warte auf dem\n"
	.string "Gipfel des Silberbergs.$"
#else
	.string "…{PLAYER}? It's me.\p"
	.string "I've kept on training.\n"
	.string "Will you battle me again?\p"
	.string "If you want, I'll be waiting on the\n"
	.string "summit of MT. SILVER.$"
#endif

Common_Text_StevenRematchCall:
#if GERMAN
	.string "Hallo, {PLAYER}{KUN}!\n"
	.string "Hier ist Troy.\p"
	.string "Mein Team ist wieder bereit.\n"
	.string "Wollen wir noch einmal kämpfen?\p"
	.string "Wenn du magst, ich warte in den\n"
	.string "Meteorfällen.$"
#else
	.string "Hello, {PLAYER}{KUN}!\n"
	.string "It's STEVEN.\p"
	.string "My team is ready again.\n"
	.string "Shall we battle once more?\p"
	.string "If you like, I'll be waiting at\n"
	.string "METEOR FALLS.$"
#endif
