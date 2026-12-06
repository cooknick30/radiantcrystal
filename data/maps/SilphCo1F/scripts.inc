SilphCo1F_MapScripts::
	.byte 0


SilphCoReceptionistScript::
	msgbox SilphCo1F_Text_SilphCoReceptionistText, MSGBOX_NPC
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


SilphCo1F_SilphCoOfficerScript_NoRoom::
	closemessage
	releaseall
	end
