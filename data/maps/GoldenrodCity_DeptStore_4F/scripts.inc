GoldenrodCity_DeptStore_4F_MapScripts::
	.byte 0


GoldenrodDeptStore4FCooltrainerMScript::
	msgbox GoldenrodDeptStore4FCooltrainerMScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore4FBugCatcherScript::
	msgbox GoldenrodDeptStore4FBugCatcherScript_Text_0, MSGBOX_NPC
	return


GoldenrodDeptStore4FDirectory::
	msgbox GoldenrodDeptStore4FDirectory_Text_0, MSGBOX_SIGN
	return


	.align 2
GoldenrodDeptStore4F_MartGoldenrod4F:
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CARBOS
	.2byte ITEM_CALCIUM
	.2byte ITEM_HP_UP
	.2byte ITEM_NONE

GoldenrodDeptStore4FClerkScript::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart GoldenrodDeptStore4F_MartGoldenrod4F
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

GoldenrodDeptStore4FGameboyKidScript::
	lock
	faceplayer
	message GoldenrodDeptStore4FGameboyKidText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 4, DIR_SOUTH
	releaseall
	end

GoldenrodDeptStore4FGameboyKidText:
	.string "Some POKéMON\n"
	.string "evolve only by\p"
	.string "being traded via a\n"
	.string "Game Link cable.\p"
	.string "I know of four:\n"
	.string "MACHOKE, KADABRA,\p"
	.string "HAUNTER and, um,\n"
	.string "GRAVELER.\p"
	.string "I heard there are\n"
	.string "others too.$"

GoldenrodDeptStore4FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript

GoldenrodDeptStore4FCooltrainerMScript_Text_0:
	.string "Hey. I love strong\n"
	.string "POKéMON.\p"
	.string "I feed them PRO-\n"
	.string "TEIN to crank up\l"
	.string "their ATTACK.$"

GoldenrodDeptStore4FBugCatcherScript_Text_0:
	.string "IRON adds to your\n"
	.string "POKéMON's DEFENSE.$"

GoldenrodDeptStore4FDirectory_Text_0:
	.string "Let Us Pump Up\n"
	.string "Your POKéMON!\p"
	.string "4F MEDICINE BOX$"
