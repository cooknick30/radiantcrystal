OaksLab_MapScripts::
	.byte 0


OaksAssistant1Script::
	msgbox OaksAssistant1Script_Text_0, MSGBOX_NPC
	return


OaksAssistant2Script::
	msgbox OaksAssistant2Script_Text_0, MSGBOX_NPC
	return


OaksAssistant3Script::
	msgbox OaksAssistant3Script_Text_0, MSGBOX_NPC
	return


OaksLabPoster1::
	msgbox OaksLabPoster1_Text_0, MSGBOX_SIGN
	return


OaksLabPoster2::
	msgbox OaksLabPoster2_Text_0, MSGBOX_SIGN
	return


OaksLabTrashcan::
	msgbox OaksLabTrashcan_Text_0, MSGBOX_SIGN
	return


OaksLabPC::
	msgbox OaksLabPC_Text_0, MSGBOX_SIGN
	return


OaksLab_Oak::
	lock
	faceplayer
	goto_if_set FLAG_OPENED_MT_SILVER, OaksLab_Oak_CheckPokedex
	goto_if_set FLAG_TALKED_TO_OAK_IN_KANTO, OaksLab_Oak_CheckBadges
	message OaksLab_OakWelcomeKantoText
	waitmessage
	waitbuttonpress
	setflag FLAG_TALKED_TO_OAK_IN_KANTO
	goto OaksLab_Oak_CheckBadges

OaksLab_Oak_CheckPokedex::
	message OaksLab_OakLabDexCheckText
	waitmessage
	waitbuttonpress
	@ TODO: special ProfOaksPCBoot
	message OaksLab_OakLabGoodbyeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OaksLab_Oak_CheckBadges::
	specialvar VAR_RESULT, Crystal_CountBadges
	compare VAR_RESULT, 16
	goto_if_eq OaksLab_Oak_OpenMtSilver
	compare VAR_RESULT, 8
	goto_if_eq OaksLab_Oak_Complain
	goto OaksLab_Oak_AhGood

OaksLab_OakWelcomeKantoText:
	.string "OAK: Ah, {PLAYER}!\n"
	.string "It's good of you\p"
	.string "to come all this\n"
	.string "way to KANTO.\p"
	.string "What do you think\n"
	.string "of the trainers\p"
	.string "out here?\n"
	.string "Pretty tough, huh?$"

OaksLab_OakLabDexCheckText:
	.string "How is your POKé-\n"
	.string "DEX coming?\p"
	.string "Let's see…$"

OaksLab_OakLabGoodbyeText:
	.string "If you're in the\n"
	.string "area, I hope you\l"
	.string "come visit again.$"

OaksLab_Oak_OpenMtSilver::
	message OaksLab_OakOpenMtSilverText
	waitmessage
	waitbuttonpress
	setflag FLAG_OPENED_MT_SILVER
	goto OaksLab_Oak_CheckPokedex

OaksLab_Oak_Complain::
	message OaksLab_OakNoKantoBadgesText
	waitmessage
	waitbuttonpress
	goto OaksLab_Oak_CheckPokedex

OaksLab_Oak_AhGood::
	message OaksLab_OakYesKantoBadgesText
	waitmessage
	waitbuttonpress
	goto OaksLab_Oak_CheckPokedex

OaksLab_OakOpenMtSilverText:
	.string "OAK: Wow! That's\n"
	.string "excellent!\p"
	.string "You collected the\n"
	.string "BADGES of GYMS in\l"
	.string "KANTO. Well done!\p"
	.string "I was right in my\n"
	.string "assessment of you.\p"
	.string "Tell you what,\n"
	.string "{PLAYER}. I'll make\p"
	.string "arrangements so\n"
	.string "that you can go to\l"
	.string "MT.SILVER.\p"
	.string "MT.SILVER is a big\n"
	.string "mountain that is\p"
	.string "home to many wild\n"
	.string "POKéMON.\p"
	.string "It's too dangerous\n"
	.string "for your average\p"
	.string "trainer, so it's\n"
	.string "off limits. But\p"
	.string "we can make an\n"
	.string "exception in your\l"
	.string "case, {PLAYER}.\p"
	.string "Go up to INDIGO\n"
	.string "PLATEAU. You can\p"
	.string "reach MT.SILVER\n"
	.string "from there.$"

OaksLab_OakNoKantoBadgesText:
	.string "OAK: Hmm? You're\n"
	.string "not collecting\l"
	.string "KANTO GYM BADGES?\p"
	.string "The GYM LEADERS in\n"
	.string "KANTO are as tough\p"
	.string "as any you battled\n"
	.string "in JOHTO.\p"
	.string "I recommend that\n"
	.string "you challenge\l"
	.string "them.$"

OaksLab_OakYesKantoBadgesText:
	.string "OAK: Ah, you're\n"
	.string "collecting KANTO\l"
	.string "GYM BADGES.\p"
	.string "I imagine that\n"
	.string "it's hard, but the\p"
	.string "experience is sure\n"
	.string "to help you.\p"
	.string "Come see me when\n"
	.string "you get them all.\p"
	.string "I'll have a gift\n"
	.string "for you.\p"
	.string "Keep trying hard,\n"
	.string "{PLAYER}!$"

OaksLabBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

OaksAssistant1Script_Text_0:
	.string "The PROF's POKéMON\n"
	.string "TALK radio program\p"
	.string "isn't aired here\n"
	.string "in KANTO.\p"
	.string "It's a shame--I'd\n"
	.string "like to hear it.$"

OaksAssistant2Script_Text_0:
	.string "Thanks to your\n"
	.string "work on the POKé-\l"
	.string "DEX, the PROF's\p"
	.string "research is coming\n"
	.string "along great.$"

OaksAssistant3Script_Text_0:
	.string "Don't tell anyone,\n"
	.string "but PROF.OAK'S\p"
	.string "POKéMON TALK isn't\n"
	.string "a live broadcast.$"

OaksLabPoster1_Text_0:
	.string "Press START to\n"
	.string "open the MENU.$"

OaksLabPoster2_Text_0:
	.string "The SAVE option is\n"
	.string "on the MENU.\p"
	.string "Use it in a timely\n"
	.string "manner.$"

OaksLabTrashcan_Text_0:
	.string "There's nothing in\n"
	.string "here…$"

OaksLabPC_Text_0:
	.string "There's an e-mail\n"
	.string "message on the PC.\p"
	.string "…\p"
	.string "PROF.OAK, how is\n"
	.string "your research\l"
	.string "coming along?\p"
	.string "I'm still plugging\n"
	.string "away.\p"
	.string "I heard rumors\n"
	.string "that {PLAYER} is\p"
	.string "getting quite a\n"
	.string "reputation.\p"
	.string "I'm delighted to\n"
	.string "hear that.\p"
	.string "ELM in NEW BARK\n"
	.string "TOWN 8-)$"
