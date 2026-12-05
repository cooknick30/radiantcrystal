CeladonDeptStore3F_MapScripts::
	.byte 0


CeladonDeptStore3FYoungsterScript::
	msgbox CeladonDeptStore3FYoungsterScript_Text_0, MSGBOX_NPC
	return


CeladonDeptStore3FSuperNerdScript::
	msgbox CeladonDeptStore3FSuperNerdScript_Text_0, MSGBOX_NPC
	return


CeladonDeptStore3FDirectory::
	msgbox CeladonDeptStore3FDirectory_Text_0, MSGBOX_SIGN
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

CeladonDeptStore3FGameboyKid1Text:
	.string "Uh-oh! I traded my\n"
	.string "POKéMON without\p"
	.string "removing the UP-\n"
	.string "GRADE from it.$"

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

CeladonDeptStore3FGameboyKid2Text:
	.string "Yeah! I'm finally\n"
	.string "getting a PORYGON!\p"
	.string "I'm no good at the\n"
	.string "slots, so I could\p"
	.string "never get enough\n"
	.string "coins…\p"
	.string "…Huh?\p"
	.string "The traded PORYGON\n"
	.string "turned into a dif-\l"
	.string "ferent POKéMON!$"

CeladonDeptStore3FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript

CeladonDeptStore3FYoungsterScript_Text_0:
	.string "I can't decide\n"
	.string "which POKéMON I\p"
	.string "should use this TM\n"
	.string "on…$"

CeladonDeptStore3FSuperNerdScript_Text_0:
	.string "The TM SHOP sells\n"
	.string "some rare moves.$"

CeladonDeptStore3FDirectory_Text_0:
	.string "3F: TM SHOP\p"
	.string "Make Your POKéMON\n"
	.string "Stronger!$"
