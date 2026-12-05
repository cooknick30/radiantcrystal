ViridianCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianCityFlypointCallback_Callback
	.byte 0


ViridianCityYoungsterScript::
	msgbox ViridianCityYoungsterScript_Text_0, MSGBOX_NPC
	return


ViridianCitySign::
	msgbox ViridianCitySign_Text_0, MSGBOX_SIGN
	return


ViridianGymSign::
	msgbox ViridianGymSign_Text_0, MSGBOX_SIGN
	return


ViridianCityWelcomeSign::
	msgbox ViridianCityWelcomeSign_Text_0, MSGBOX_SIGN
	return


TrainerHouseSign::
	msgbox TrainerHouseSign_Text_0, MSGBOX_SIGN
	return


ViridianCityPokecenterSign::
	msgbox ViridianCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


ViridianCityMartSign::
	msgbox ViridianCityMartSign_Text_0, MSGBOX_SIGN
	return


ViridianCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_VIRIDIAN
	end

ViridianCityCoffeeGramps::
	lock
	faceplayer
	message ViridianCityCoffeeGrampsQuestionText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq ViridianCityCoffeeGramps_no
	message ViridianCityCoffeeGrampsBelievedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ViridianCityCoffeeGrampsQuestionText:
	.string "Hey, kid! I just\n"
	.string "had a double shot\p"
	.string "of espresso, and\n"
	.string "I am wired!\p"
	.string "I need to talk to\n"
	.string "someone, so you'll\l"
	.string "have to do!\p"
	.string "I might not look\n"
	.string "like much now, but\p"
	.string "I was an expert at\n"
	.string "catching POKéMON.\p"
	.string "Do you believe me?$"

ViridianCityCoffeeGramps_no::
	message ViridianCityCoffeeGrampsDoubtedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ViridianCityCoffeeGrampsBelievedText:
	.string "Good, good. Yes, I\n"
	.string "was something out\p"
	.string "of the ordinary,\n"
	.string "let me tell you!$"

ViridianCityCoffeeGrampsDoubtedText:
	.string "What? You little\n"
	.string "whelp!\p"
	.string "If I were just a\n"
	.string "bit younger, I'd\p"
	.string "show you a thing\n"
	.string "or two. Humph!$"

ViridianCityGrampsNearGym::
	lock
	faceplayer
	goto_if_set FLAG_BLUE_IN_CINNABAR, ViridianCityGrampsNearGym_BlueReturned
	message ViridianCityGrampsNearGymText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ViridianCityGrampsNearGym_BlueReturned::
	message ViridianCityGrampsNearGymBlueReturnedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ViridianCityGrampsNearGymText:
	.string "This GYM didn't\n"
	.string "have a LEADER\l"
	.string "until recently.\p"
	.string "A young man from\n"
	.string "PALLET became the\p"
	.string "LEADER, but he's\n"
	.string "often away.$"

ViridianCityGrampsNearGymBlueReturnedText:
	.string "Are you going to\n"
	.string "battle the LEADER?\p"
	.string "Good luck to you.\n"
	.string "You'll need it.$"

ViridianCityDreamEaterFisher::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM42_DREAM_EATER, ViridianCityDreamEaterFisher_GotDreamEater
	message ViridianCityDreamEaterFisherText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitem TM_DREAM_EATER
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq ViridianCityDreamEaterFisher_NoRoomForDreamEater
	setflag FLAG_GOT_TM42_DREAM_EATER
	goto ViridianCityDreamEaterFisher_GotDreamEater

ViridianCityDreamEaterFisher_GotDreamEater::
	message ViridianCityDreamEaterFisherGotDreamEaterText
	waitmessage
	waitbuttonpress
	goto ViridianCityDreamEaterFisher_NoRoomForDreamEater

ViridianCityDreamEaterFisherText:
	.string "Yawn!\p"
	.string "I must have dozed\n"
	.string "off in the sun.\p"
	.string "…I had this dream\n"
	.string "about a DROWZEE\p"
	.string "eating my dream.\n"
	.string "Weird, huh?\p"
	.string "Huh?\n"
	.string "What's this?\p"
	.string "Where did this TM\n"
	.string "come from?\p"
	.string "This is spooky!\n"
	.string "Here, you can have\l"
	.string "this TM.$"

ViridianCityDreamEaterFisher_NoRoomForDreamEater::
	closemessage
	releaseall
	end

ViridianCityDreamEaterFisherGotDreamEaterText:
	.string "TM42 contains\n"
	.string "DREAM EATER…\p"
	.string "…Zzzzz…$"

ViridianCityYoungsterScript_Text_0:
	.string "I heard that there\n"
	.string "are many items on\p"
	.string "the ground in\n"
	.string "VIRIDIAN FOREST.$"

ViridianCitySign_Text_0:
	.string "VIRIDIAN CITY\p"
	.string "The Eternally\n"
	.string "Green Paradise$"

ViridianGymSign_Text_0:
	.string "VIRIDIAN CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: …\p"
	.string "The rest of the\n"
	.string "text is illegible…$"

ViridianCityWelcomeSign_Text_0:
	.string "WELCOME TO\n"
	.string "VIRIDIAN CITY,\p"
	.string "THE GATEWAY TO\n"
	.string "INDIGO PLATEAU$"

TrainerHouseSign_Text_0:
	.string "TRAINER HOUSE\p"
	.string "The Club for Top\n"
	.string "Trainer Battles$"

ViridianCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

ViridianCityMartSign_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"
