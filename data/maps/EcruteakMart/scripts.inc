EcruteakMart_MapScripts::
	.byte 0


EcruteakMartSuperNerdScript::
	msgbox EcruteakMartSuperNerdScript_Text_0, MSGBOX_NPC
	return


EcruteakMartGrannyScript::
	msgbox EcruteakMartGrannyScript_Text_0, MSGBOX_NPC
	return


	.align 2
EcruteakMart_MartEcruteak:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_NONE

EcruteakMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart EcruteakMart_MartEcruteak
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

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
