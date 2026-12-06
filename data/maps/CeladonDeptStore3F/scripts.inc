CeladonDeptStore3F_MapScripts::
	.byte 0


CeladonDeptStore3FYoungsterScript::
	msgbox CeladonDeptStore3F_Text_CeladonDeptStore3FYoungsterText, MSGBOX_NPC
	return


CeladonDeptStore3FSuperNerdScript::
	msgbox CeladonDeptStore3F_Text_CeladonDeptStore3FSuperNerdText, MSGBOX_NPC
	return


CeladonDeptStore3FDirectory::
	msgbox CeladonDeptStore3F_Text_CeladonDeptStore3FDirectoryText, MSGBOX_SIGN
	return


	.align 2
CeladonDeptStore3F_MartCeladon3F:
	.2byte ITEM_TM10_HIDDEN_POWER
	.2byte ITEM_TM11_SUNNY_DAY
	.2byte ITEM_TM17_PROTECT
	.2byte ITEM_TM18_RAIN_DANCE
	.2byte ITEM_TM37_SANDSTORM
	.2byte ITEM_NONE

CeladonDeptStore3FClerkScript::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart CeladonDeptStore3F_MartCeladon3F
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

CeladonDeptStore3FGameboyKid1Script::
	lock
	faceplayer
	message CeladonDeptStore3FGameboyKid1Text
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 3, DIR_SOUTH
	releaseall
	end


CeladonDeptStore3FGameboyKid2Script::
	lock
	faceplayer
	message CeladonDeptStore3FGameboyKid2Text
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 4, DIR_SOUTH
	releaseall
	end


CeladonDeptStore3FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript
