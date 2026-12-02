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
	.string "Wenn du willst, warte ich auf dem\n"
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
	.string "Wenn du magst, warte ich in den\n"
	.string "Meteorfällen.$"
#else
	.string "Hello, {PLAYER}{KUN}!\n"
	.string "It's STEVEN.\p"
	.string "My team is ready again.\n"
	.string "Shall we battle once more?\p"
	.string "If you like, I'll be waiting at\n"
	.string "METEOR FALLS.$"
#endif

@ Origin Jade: the first win over Blue or Silver registers him in the PokeCom (the
@ entry follows his flag, src/pokenav_match_call_data.c). Boss in VAR_0x8004.
Common_EventScript_RegisterBoss::
	special BufferBossName
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox Common_Text_RegisteredBoss, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	return

Common_Text_RegisteredBoss:
#if GERMAN
	.string "{STR_VAR_1} wurde im PokéCom\n"
	.string "registriert.$"
#else
	.string "Registered {STR_VAR_1}\n"
	.string "in the POKéGEAR.$"
#endif

@ Calls from the PokeCom after the first win (BufferBossMatchCallText): Ready while
@ the rematch is open, Resting until the boss calls himself.
Common_Text_BlueMatchCallReady::
#if GERMAN
	.string "Hey, {PLAYER}! Mein Team ist\n"
	.string "wieder topfit.\p"
	.string "Ich warte in der Arena von\n"
	.string "Vertania City auf dich!$"
#else
	.string "Hey, {PLAYER}! My team's back in\n"
	.string "top shape.\p"
	.string "I'm waiting for you at the\n"
	.string "VIRIDIAN GYM!$"
#endif

Common_Text_BlueMatchCallResting::
#if GERMAN
	.string "Hey, {PLAYER}! Mein Team braucht\n"
	.string "noch ein bisschen Training.\p"
	.string "Ich rufe dich an, wenn wir\n"
	.string "bereit sind!$"
#else
	.string "Hey, {PLAYER}! My team still needs\n"
	.string "a bit more training.\p"
	.string "I'll call you when we're ready!$"
#endif

Common_Text_SilverMatchCallReady::
#if GERMAN
	.string "…{PLAYER}? Ich bin bereit.\p"
	.string "Ich warte auf dem Gipfel des\n"
	.string "Silberbergs. Komm, wenn du dich\l"
	.string "traust.$"
#else
	.string "…{PLAYER}? I'm ready.\p"
	.string "I'm waiting on the summit of\n"
	.string "MT. SILVER. Come if you dare.$"
#endif

Common_Text_SilverMatchCallResting::
#if GERMAN
	.string "…Was willst du?\p"
	.string "Ich trainiere noch. Ich melde mich,\n"
	.string "wenn ich bereit bin.$"
#else
	.string "…What do you want?\p"
	.string "I'm still training. I'll call you\n"
	.string "when I'm ready.$"
#endif

Common_Text_StevenMatchCallReady::
#if GERMAN
	.string "Troy: Hallo, {PLAYER}{KUN}!\p"
	.string "Mein Team ist bereit. Ich warte\n"
	.string "in den Meteorfällen auf dich.$"
#else
	.string "STEVEN: Hello, {PLAYER}{KUN}!\p"
	.string "My team is ready. I'll be waiting\n"
	.string "for you at METEOR FALLS.$"
#endif

Common_Text_StevenMatchCallResting::
#if GERMAN
	.string "Troy: Hallo, {PLAYER}{KUN}!\p"
	.string "Mein Team erholt sich noch von\n"
	.string "unserem Kampf.\p"
	.string "Ich rufe dich an, wenn wir\n"
	.string "bereit sind.$"
#else
	.string "STEVEN: Hello, {PLAYER}{KUN}!\p"
	.string "My team is still recovering from\n"
	.string "our battle.\p"
	.string "I'll call you once we're ready.$"
#endif
