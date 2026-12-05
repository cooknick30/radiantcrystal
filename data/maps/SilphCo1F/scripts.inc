SilphCo1F_MapScripts::
	.byte 0


SilphCoReceptionistScript::
	msgbox SilphCoReceptionistScript_Text_0, MSGBOX_NPC
	return


SilphCo1F_SilphCoOfficerScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_UP_GRADE, SilphCo1F_SilphCoOfficerScript_GotUpGrade
	message SilphCo1F_SilphCoOfficerText
	waitmessage
	waitbuttonpress
	giveitem ITEM_UP_GRADE, 1
	compare VAR_RESULT, FALSE
	goto_if_eq SilphCo1F_SilphCoOfficerScript_NoRoom
	setflag FLAG_GOT_UP_GRADE
	goto SilphCo1F_SilphCoOfficerScript_GotUpGrade

SilphCo1F_SilphCoOfficerScript_GotUpGrade::
	message SilphCo1F_SilphCoOfficerText_GotUpGrade
	waitmessage
	waitbuttonpress
	goto SilphCo1F_SilphCoOfficerScript_NoRoom

SilphCo1F_SilphCoOfficerText:
	.string "Only employees are\n"
	.string "permitted to go\l"
	.string "upstairs.\p"
	.string "But since you came\n"
	.string "such a long way,\p"
	.string "have this neat\n"
	.string "little souvenir.$"

SilphCo1F_SilphCoOfficerScript_NoRoom::
	closemessage
	releaseall
	end

SilphCo1F_SilphCoOfficerText_GotUpGrade:
	.string "It's SILPH CO.'s\n"
	.string "latest product.\p"
	.string "It's not for sale\n"
	.string "anywhere yet.$"

SilphCoReceptionistScript_Text_0:
	.string "Welcome. This is\n"
	.string "SILPH CO.'s HEAD\l"
	.string "OFFICE BUILDING.$"
