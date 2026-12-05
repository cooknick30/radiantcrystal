GoldenrodCity_House2_MapScripts::
	.byte 0


GoldenrodPPSpeechHouseFisherScript::
	msgbox GoldenrodPPSpeechHouseFisherScript_Text_0, MSGBOX_NPC
	return


GoldenrodPPSpeechHouseLassScript::
	msgbox GoldenrodPPSpeechHouseLassScript_Text_0, MSGBOX_NPC
	return


GoldenrodPPSpeechHouseBookshelf1::
	lockall
	goto Crystal_Std_MagazineBookshelfScript

GoldenrodPPSpeechHouseBookshelf2::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

GoldenrodPPSpeechHouseRadio::
	lockall
	goto Crystal_Std_Radio2Script

GoldenrodPPSpeechHouseFisherScript_Text_0:
	.string "Once while I was\n"
	.string "battling, my\p"
	.string "POKéMON couldn't\n"
	.string "make any moves.\p"
	.string "The POWER POINTS,\n"
	.string "or PP, of its\p"
	.string "moves were all\n"
	.string "gone.$"

GoldenrodPPSpeechHouseLassScript_Text_0:
	.string "Sometimes, a\n"
	.string "healthy POKéMON\p"
	.string "may be unable to\n"
	.string "use its moves.\p"
	.string "If that happens,\n"
	.string "heal it at a POKé-\l"
	.string "MON CENTER or use\l"
	.string "an item.$"
