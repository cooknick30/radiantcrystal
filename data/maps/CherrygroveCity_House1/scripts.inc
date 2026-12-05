CherrygroveCity_House1_MapScripts::
	.byte 0


CherrygroveGymSpeechHousePokefanMScript::
	msgbox CherrygroveGymSpeechHousePokefanMScript_Text_0, MSGBOX_NPC
	return


CherrygroveGymSpeechHouseBugCatcherScript::
	msgbox CherrygroveGymSpeechHouseBugCatcherScript_Text_0, MSGBOX_NPC
	return


CherrygroveGymSpeechHouseBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript

CherrygroveGymSpeechHousePokefanMScript_Text_0:
	.string "You're trying to\n"
	.string "see how good you\p"
	.string "are as a POKéMON\n"
	.string "trainer?\p"
	.string "You better visit\n"
	.string "the POKéMON GYMS\p"
	.string "all over JOHTO and\n"
	.string "collect BADGES.$"

CherrygroveGymSpeechHouseBugCatcherScript_Text_0:
	.string "When I get older,\n"
	.string "I'm going to be a\l"
	.string "GYM LEADER!\p"
	.string "I make my POKéMON\n"
	.string "battle with my\p"
	.string "friend's to make\n"
	.string "them tougher!$"
