Route9_MapScripts::
	.byte 0


Route9Sign::
	msgbox Route9Sign_Text_0, MSGBOX_SIGN
	return


Route9_TrainerCamperDean::
	trainerbattle_single TRAINER_CAMPER_DEAN, Route9_CamperDeanSeenText, Route9_CamperDeanBeatenText
	goto Route9_TrainerCamperDean_Script

Route9_CamperDeanSeenText:
	.string "I came to explore\n"
	.string "ROCK TUNNEL.$"

Route9_CamperDeanBeatenText:
	.string "Whoa! Danger, man.$"

Route9_TrainerCamperDean_Script::
	message Route9_CamperDeanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route9_CamperDeanAfterBattleText:
	.string "My POKéMON were\n"
	.string "hurt before even\p"
	.string "entering ROCK\n"
	.string "TUNNEL.\p"
	.string "I'd better take\n"
	.string "them to a POKéMON\l"
	.string "CENTER right away.$"

Route9_TrainerPicnickerHeidi::
	trainerbattle_single TRAINER_PICNICKER_HEIDI, Route9_PicnickerHeidiSeenText, Route9_PicnickerHeidiBeatenText
	goto Route9_TrainerPicnickerHeidi_Script

Route9_PicnickerHeidiSeenText:
	.string "Have you ever been\n"
	.string "to a picnic?\p"
	.string "They're so much\n"
	.string "fun!$"

Route9_PicnickerHeidiBeatenText:
	.string "Ohhhh!$"

Route9_TrainerPicnickerHeidi_Script::
	message Route9_PicnickerHeidiAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route9_PicnickerHeidiAfterBattleText:
	.string "We bake lots of\n"
	.string "goodies and share\p"
	.string "them all around.\n"
	.string "They're delicious!$"

Route9_TrainerCamperSid::
	trainerbattle_single TRAINER_CAMPER_SID, Route9_CamperSidSeenText, Route9_CamperSidBeatenText
	goto Route9_TrainerCamperSid_Script

Route9_CamperSidSeenText:
	.string "Hey, you!\n"
	.string "Don't litter!$"

Route9_CamperSidBeatenText:
	.string "I was just point-\n"
	.string "ing out…$"

Route9_TrainerCamperSid_Script::
	message Route9_CamperSidAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route9_CamperSidAfterBattleText:
	.string "Sorry. You weren't\n"
	.string "littering. It was\l"
	.string "my mistake.$"

Route9_TrainerPicnickerEdna::
	trainerbattle_single TRAINER_PICNICKER_EDNA, Route9_PicnickerEdnaSeenText, Route9_PicnickerEdnaBeatenText
	goto Route9_TrainerPicnickerEdna_Script

Route9_PicnickerEdnaSeenText:
	.string "People shouldn't\n"
	.string "leave any litter\l"
	.string "behind.$"

Route9_PicnickerEdnaBeatenText:
	.string "Ohh… I lost…$"

Route9_TrainerPicnickerEdna_Script::
	message Route9_PicnickerEdnaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route9_PicnickerEdnaAfterBattleText:
	.string "Conserving energy\n"
	.string "is important, but\p"
	.string "the environment is\n"
	.string "even more vital.$"

Route9_TrainerHikerTim::
	trainerbattle_single TRAINER_HIKER_TIM, Route9_HikerTimSeenText, Route9_HikerTimBeatenText
	goto Route9_TrainerHikerTim_Script

Route9_HikerTimSeenText:
	.string "She'll be coming\n"
	.string "'round MT.SILVER\l"
	.string "when she comes…\p"
	.string "MT.SILVER is in\n"
	.string "JOHTO, right?$"

Route9_HikerTimBeatenText:
	.string "I was too busy\n"
	.string "singing…$"

Route9_TrainerHikerTim_Script::
	message Route9_HikerTimAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route9_HikerTimAfterBattleText:
	.string "Battles are about\n"
	.string "concentration.$"

Route9_TrainerHikerSidney::
	trainerbattle_single TRAINER_HIKER_SIDNEY, Route9_HikerSidneySeenText, Route9_HikerSidneyBeatenText
	goto Route9_TrainerHikerSidney_Script

Route9_HikerSidneySeenText:
	.string "I'll tell you a\n"
	.string "secret.\p"
	.string "But first, we\n"
	.string "battle!$"

Route9_HikerSidneyBeatenText:
	.string "Oh, dang!\n"
	.string "I lost that…$"

Route9_TrainerHikerSidney_Script::
	message Route9_HikerSidneyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route9_HikerSidneyAfterBattleText:
	.string "The POWER PLANT is\n"
	.string "across a small\l"
	.string "river.$"

Route9Sign_Text_0:
	.string "ROUTE 9\p"
	.string "CERULEAN CITY -\n"
	.string "ROCK TUNNEL$"
