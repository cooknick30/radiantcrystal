CeladonDeptStore4F_MapScripts::
	.byte 0


CeladonDeptStore4FSuperNerdScript::
	msgbox CeladonDeptStore4FSuperNerdScript_Text_0, MSGBOX_NPC
	return


CeladonDeptStore4FYoungsterScript::
	msgbox CeladonDeptStore4FYoungsterScript_Text_0, MSGBOX_NPC
	return


CeladonDeptStore4FDirectory::
	msgbox CeladonDeptStore4FDirectory_Text_0, MSGBOX_SIGN
	return


	.align 2
CeladonDeptStore4F_MartCeladon4F:
	.2byte ITEM_POKE_DOLL
	.2byte ITEM_NONE

CeladonDeptStore4FClerkScript::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart CeladonDeptStore4F_MartCeladon4F
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

CeladonDeptStore4FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript

CeladonDeptStore4FSuperNerdScript_Text_0:
	.string "I'm here to buy\n"
	.string "SURF MAIL to send\l"
	.string "to my girlfriend.$"

CeladonDeptStore4FYoungsterScript_Text_0:
	.string "This is the only\n"
	.string "place where you\p"
	.string "can buy LOVELY\n"
	.string "MAIL.$"

CeladonDeptStore4FDirectory_Text_0:
	.string "Express Yourself\n"
	.string "With Gifts!\p"
	.string "4F: WISEMAN GIFTS$"
