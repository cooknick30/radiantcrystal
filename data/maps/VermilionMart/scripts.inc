VermilionMart_MapScripts::
	.byte 0


VermilionMartSuperNerdScript::
	msgbox VermilionMartSuperNerdScript_Text_0, MSGBOX_NPC
	return


VermilionMartBeautyScript::
	msgbox VermilionMartBeautyScript_Text_0, MSGBOX_NPC
	return


	.align 2
VermilionMart_MartVermilion:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_NONE

VermilionMartClerkScript::
	lock
	message gText_HowMayIHelpYou
	waitmessage
	pokemart VermilionMart_MartVermilion
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

VermilionMartSuperNerdScript_Text_0:
	.string "TEAM ROCKET is no\n"
	.string "longer in KANTO.\p"
	.string "That alone makes\n"
	.string "me happy.$"

VermilionMartBeautyScript_Text_0:
	.string "I'm thinking about\n"
	.string "going shopping in\l"
	.string "SAFFRON.$"
