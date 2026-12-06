GoldenrodCity_DeptStore_4F_MapScripts::
	.byte 0


GoldenrodDeptStore4FCooltrainerMScript::
	msgbox GoldenrodDeptStore4F_Text_GoldenrodDeptStore4FCooltrainerMText, MSGBOX_NPC
	return


GoldenrodDeptStore4FBugCatcherScript::
	msgbox GoldenrodDeptStore4F_Text_GoldenrodDeptStore4FBugCatcherText, MSGBOX_NPC
	return


GoldenrodDeptStore4FDirectory::
	msgbox GoldenrodDeptStore4F_Text_GoldenrodDeptStore4FDirectoryText, MSGBOX_SIGN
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


GoldenrodDeptStore4FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript
