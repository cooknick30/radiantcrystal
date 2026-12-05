CeladonDeptStore2F_MapScripts::
	.byte 0


CeladonDeptStore2FPokefanMScript::
	msgbox CeladonDeptStore2FPokefanMScript_Text_0, MSGBOX_NPC
	return


CeladonDeptStore2FYoungsterScript::
	msgbox CeladonDeptStore2FYoungsterScript_Text_0, MSGBOX_NPC
	return


CeladonDeptStore2FDirectory::
	msgbox CeladonDeptStore2FDirectory_Text_0, MSGBOX_SIGN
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

CeladonDeptStore2FPokefanMScript_Text_0:
	.string "I just recently\n"
	.string "became a trainer.\p"
	.string "My son encouraged\n"
	.string "me to do it.\p"
	.string "I'm impressed by\n"
	.string "the selection of\l"
	.string "convenient items.$"

CeladonDeptStore2FYoungsterScript_Text_0:
	.string "My dad's having a\n"
	.string "hard time learning\p"
	.string "the names of items\n"
	.string "and how they are\p"
	.string "supposed to be\n"
	.string "used…$"

CeladonDeptStore2FDirectory_Text_0:
	.string "Top Grade Items\n"
	.string "for Trainers!\p"
	.string "2F: TRAINER'S\n"
	.string "    MARKET$"
