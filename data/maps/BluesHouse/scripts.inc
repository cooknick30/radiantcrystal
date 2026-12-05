BluesHouse_MapScripts::
	.byte 0


BluesHouse_DaisyScript::
	lock
	faceplayer
	@ TODO: readvar VAR_HOUR
	compare VAR_RESULT, 15
	goto_if_eq BluesHouse_DaisyScript_ThreePM
	message BluesHouse_DaisyHelloText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BluesHouse_DaisyScript_ThreePM::
	goto_if_set FLAG_ENGINE_DAISYS_GROOMING, BluesHouse_DaisyScript_AlreadyGroomedMon
	message BluesHouse_DaisyOfferGroomingText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BluesHouse_DaisyScript_Refused
	message BluesHouse_DaisyWhichMonText
	waitmessage
	waitbuttonpress
	@ TODO: special DaisysGrooming
	compare VAR_RESULT, 0
	goto_if_eq BluesHouse_DaisyScript_Refused
	compare VAR_RESULT, 1
	goto_if_eq BluesHouse_DaisyScript_CantGroomEgg
	setflag FLAG_ENGINE_DAISYS_GROOMING
	message BluesHouse_DaisyAlrightText
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_WHITE
	playbgm MUS_HEAL, FALSE
	delay 120
	fadescreen FADE_FROM_WHITE
	fadedefaultbgm
	message BluesHouse_GroomedMonLooksContentText
	waitmessage
	@ TODO: special PlayCurMonCry
	waitbuttonpress
	message BluesHouse_DaisyAllDoneText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BluesHouse_DaisyHelloText:
	.string "DAISY: Hi! My kid\n"
	.string "brother is the GYM\p"
	.string "LEADER in VIRIDIAN\n"
	.string "CITY.\p"
	.string "But he goes out\n"
	.string "of town so often,\p"
	.string "it causes problems\n"
	.string "for the trainers.$"

BluesHouse_DaisyScript_AlreadyGroomedMon::
	message BluesHouse_DaisyAlreadyGroomedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BluesHouse_DaisyOfferGroomingText:
	.string "DAISY: Hi! Good\n"
	.string "timing. I'm about\l"
	.string "to have some tea.\p"
	.string "Would you like to\n"
	.string "join me?\p"
	.string "Oh, your POKéMON\n"
	.string "are a bit dirty.\p"
	.string "Would you like me\n"
	.string "to groom one?$"

BluesHouse_DaisyScript_Refused::
	message BluesHouse_DaisyRefusedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BluesHouse_DaisyWhichMonText:
	.string "DAISY: Which one\n"
	.string "should I groom?$"

BluesHouse_DaisyScript_CantGroomEgg::
	message BluesHouse_DaisyCantGroomEggText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BluesHouse_DaisyAlrightText:
	.string "DAISY: OK, I'll\n"
	.string "get it looking\l"
	.string "nice in no time.$"

BluesHouse_GroomedMonLooksContentText:
	.string "{STR_VAR_1} looks\n"
	.string "content.$"

BluesHouse_DaisyAllDoneText:
	.string "DAISY: There you\n"
	.string "go! All done.\p"
	.string "See? Doesn't it\n"
	.string "look nice?\p"
	.string "It's such a cute\n"
	.string "POKéMON.$"

BluesHouse_DaisyAlreadyGroomedText:
	.string "DAISY: I always\n"
	.string "have tea around\p"
	.string "this time. Come\n"
	.string "join me.$"

BluesHouse_DaisyRefusedText:
	.string "DAISY: You don't\n"
	.string "want to have one\p"
	.string "groomed? OK, we'll\n"
	.string "just have tea.$"

BluesHouse_DaisyCantGroomEggText:
	.string "DAISY: Oh, sorry.\n"
	.string "I honestly can't\l"
	.string "groom an EGG.$"
