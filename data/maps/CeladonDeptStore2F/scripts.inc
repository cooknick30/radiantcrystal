CeladonDeptStore2F_MapScripts::
	.byte 0


CeladonDeptStore2FPokefanMScript::
	msgbox CeladonDeptStore2F_Text_CeladonDeptStore2FPokefanMText, MSGBOX_NPC
	return


CeladonDeptStore2FYoungsterScript::
	msgbox CeladonDeptStore2F_Text_CeladonDeptStore2FYoungsterText, MSGBOX_NPC
	return


CeladonDeptStore2FDirectory::
	msgbox CeladonDeptStore2F_Text_CeladonDeptStore2FDirectoryText, MSGBOX_SIGN
	return


	.align 2
CeladonDeptStore2F_MartCeladon2F1:
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_NONE

CeladonDeptStore2FClerk1Script::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart CeladonDeptStore2F_MartCeladon2F1
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

	.align 2
CeladonDeptStore2F_MartCeladon2F2:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_NONE

CeladonDeptStore2FClerk2Script::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart CeladonDeptStore2F_MartCeladon2F2
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

CeladonDeptStore2FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript
