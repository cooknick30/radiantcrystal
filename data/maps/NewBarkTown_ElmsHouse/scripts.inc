NewBarkTown_ElmsHouse_MapScripts::
	.byte 0


ElmsWife::
	msgbox ElmsWife_Text_0, MSGBOX_NPC
	return


ElmsSon::
	msgbox ElmsSon_Text_0, MSGBOX_NPC
	return


ElmsHousePC::
	msgbox ElmsHousePC_Text_0, MSGBOX_SIGN
	return


ElmsHouseBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

ElmsWife_Text_0:
	.string "Hi, {PLAYER}! My\n"
	.string "husband's always\p"
	.string "so busy--I hope\n"
	.string "he's OK.\p"
	.string "When he's caught\n"
	.string "up in his POKéMON\p"
	.string "research, he even\n"
	.string "forgets to eat.$"

ElmsSon_Text_0:
	.string "When I grow up,\n"
	.string "I'm going to help\l"
	.string "my dad!\p"
	.string "I'm going to be a\n"
	.string "great POKéMON\l"
	.string "professor!$"

ElmsHousePC_Text_0:
	.string "POKéMON. Where do\n"
	.string "they come from? \p"
	.string "Where are they\n"
	.string "going?\p"
	.string "Why has no one\n"
	.string "ever witnessed a\l"
	.string "POKéMON's birth?\p"
	.string "I want to know! I\n"
	.string "will dedicate my\p"
	.string "life to the study\n"
	.string "of POKéMON!\p"
	.string "…\p"
	.string "It's a part of\n"
	.string "PROF.ELM's re-\l"
	.string "search papers.$"
