EcruteakMart_MapScripts::
	.byte 0


EcruteakMartClerkScript::
	end


EcruteakMartSuperNerdScript::
	msgbox EcruteakMartSuperNerdScript_Text_0, MSGBOX_NPC
	return


EcruteakMartGrannyScript::
	msgbox EcruteakMartGrannyScript_Text_0, MSGBOX_NPC
	return


EcruteakMartSuperNerdScript_Text_0:
	.string "My EEVEE evolved\n"
	.string "into an ESPEON.\p"
	.string "But my friend's\n"
	.string "EEVEE turned into\l"
	.string "an UMBREON.\p"
	.string "I wonder why? We\n"
	.string "both were raising\p"
	.string "our EEVEE in the\n"
	.string "same way…$"

EcruteakMartGrannyScript_Text_0:
	.string "If you use REVIVE,\n"
	.string "a POKéMON that's\p"
	.string "fainted will wake\n"
	.string "right up.$"
