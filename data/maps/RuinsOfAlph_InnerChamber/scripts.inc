RuinsOfAlph_InnerChamber_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlph_InnerChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

RuinsOfAlph_InnerChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_RUINS_OF_ALPH_INNER_CHAMBER, SCENE_RUINSOFALPHINNERCHAMBER_STRANGE_PRESENCE, RuinsOfAlphInnerChamberStrangePresenceScene
	.2byte 0


RuinsOfAlphInnerChamberFisherScript::
	msgbox RuinsOfAlphInnerChamberFisherScript_Text_0, MSGBOX_NPC
	return


RuinsOfAlphInnerChamberTeacherScript::
	msgbox RuinsOfAlphInnerChamberTeacherScript_Text_0, MSGBOX_NPC
	return


RuinsOfAlphInnerChamberGrampsScript::
	msgbox RuinsOfAlphInnerChamberGrampsScript_Text_0, MSGBOX_NPC
	return


RuinsOfAlphInnerChamberStatue::
	msgbox RuinsOfAlphInnerChamberStatue_Text_0, MSGBOX_SIGN
	return


RuinsOfAlphInnerChamberStrangePresenceScene::
	lockall
	goto RuinsOfAlphInnerChamberStrangePresenceScript

RuinsOfAlphInnerChamberStrangePresenceScript::
	message RuinsOfAlphInnerChamber_RuinsOfAlphStrangePresenceText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_RUINS_OF_ALPH_INNER_CHAMBER, SCENE_RUINSOFALPHINNERCHAMBER_NOOP
	setflag FLAG_MADE_UNOWN_APPEAR_IN_RUINS
	clearflag FLAG_RUINS_OF_ALPH_OUTSIDE_TOURIST_FISHER
	releaseall
	end

RuinsOfAlphInnerChamber_RuinsOfAlphStrangePresenceText:
	.string "There is a strange\n"
	.string "presence here…$"

RuinsOfAlphInnerChamberFisherScript_Text_0:
	.string "This is a big\n"
	.string "room, but there's\l"
	.string "nothing here.$"

RuinsOfAlphInnerChamberTeacherScript_Text_0:
	.string "This place has a\n"
	.string "mystical quality\l"
	.string "to it.\p"
	.string "It feels sort of\n"
	.string "ethereal even.$"

RuinsOfAlphInnerChamberGrampsScript_Text_0:
	.string "Ancient buildings\n"
	.string "are often tombs of\l"
	.string "kings.\p"
	.string "Like the pyramids,\n"
	.string "for instance.$"

RuinsOfAlphInnerChamberStatue_Text_0:
	.string "It's a replica of\n"
	.string "an ancient POKé-\l"
	.string "MON.$"
