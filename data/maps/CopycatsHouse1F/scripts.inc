CopycatsHouse1F_MapScripts::
	.byte 0


CopycatsHouse1FPokefanMScript::
	msgbox CopycatsHouse1FPokefanMScript_Text_0, MSGBOX_NPC
	return


CopycatsHouse1FPokefanFScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, CopycatsHouse1FPokefanFScript_ReturnedMachinePart
	message CopycatsHouse1FPokefanFText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CopycatsHouse1FPokefanFScript_ReturnedMachinePart::
	message CopycatsHouse1FPokefanFText_ReturnedMachinePart
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CopycatsHouse1FPokefanFText:
	.string "My daughter is so\n"
	.string "self-centered…\p"
	.string "She only has a few\n"
	.string "friends.$"

CopycatsHouse1FPokefanFText_ReturnedMachinePart:
	.string "She recently lost\n"
	.string "the POKé DOLL that\p"
	.string "a boy gave her\n"
	.string "three years ago.\p"
	.string "Ever since then,\n"
	.string "she's gotten even\l"
	.string "better at mimicry…$"

CopycatsHouse1FBlisseyScript::
	lock
	message CopycatsHouse1FBlisseyText
	waitmessage
	playmoncry SPECIES_BLISSEY, 0
	waitbuttonpress
	closemessage
	releaseall
	end

CopycatsHouse1FBlisseyText:
	.string "BLISSEY: Bliisii!$"

CopycatsHouse1FPokefanMScript_Text_0:
	.string "My daughter likes\n"
	.string "to mimic people.\p"
	.string "Her mimicry has\n"
	.string "earned her the\p"
	.string "nickname COPYCAT\n"
	.string "around here.$"
