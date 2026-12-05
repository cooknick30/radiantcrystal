SaffronCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SaffronCityFlypointCallback_Callback
	.byte 0


SaffronCityCooltrainerMScript::
	msgbox SaffronCityCooltrainerMScript_Text_0, MSGBOX_NPC
	return


SaffronCityCooltrainerFScript::
	msgbox SaffronCityCooltrainerFScript_Text_0, MSGBOX_NPC
	return


SaffronCityYoungster1Script::
	msgbox SaffronCityYoungster1Script_Text_0, MSGBOX_NPC
	return


SaffronCityYoungster2Script::
	msgbox SaffronCityYoungster2Script_Text_0, MSGBOX_NPC
	return


SaffronCityLass2Script::
	msgbox SaffronCityLass2Script_Text_0, MSGBOX_NPC
	return


SaffronCitySign::
	msgbox SaffronCitySign_Text_0, MSGBOX_SIGN
	return


SaffronGymSign::
	msgbox SaffronGymSign_Text_0, MSGBOX_SIGN
	return


FightingDojoSign::
	msgbox FightingDojoSign_Text_0, MSGBOX_SIGN
	return


SilphCoSign::
	msgbox SilphCoSign_Text_0, MSGBOX_SIGN
	return


MrPsychicsHouseSign::
	msgbox MrPsychicsHouseSign_Text_0, MSGBOX_SIGN
	return


SaffronCityMagnetTrainStationSign::
	msgbox SaffronCityMagnetTrainStationSign_Text_0, MSGBOX_SIGN
	return


SaffronCityPokecenterSign::
	msgbox SaffronCityPokecenterSign_Text_0, MSGBOX_SIGN
	return


SaffronCityMartSign::
	msgbox SaffronCityMartSign_Text_0, MSGBOX_SIGN
	return


SaffronCityFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_SAFFRON
	end

SaffronCityLass1Script::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, SaffronCityLass1Script_ReturnedMachinePart
	message SaffronCityLass1Text
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronCityLass1Script_ReturnedMachinePart::
	message SaffronCityLass1Text_ReturnedMachinePart
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronCityLass1Text:
	.string "A little girl who\n"
	.string "is an expert at\p"
	.string "mimicking people\n"
	.string "lives here.\p"
	.string "She even mimics\n"
	.string "the people she's\p"
	.string "conversing with.\n"
	.string "It's confusing.$"

SaffronCityLass1Text_ReturnedMachinePart:
	.string "The COPYCAT girl\n"
	.string "looked unhappy.\p"
	.string "She said she lost\n"
	.string "her favorite POKé\l"
	.string "DOLL--CLEFAIRY.$"

SaffronCityPokefanMScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, SaffronCityPokefanMScript_ReturnedMachinePart
	message SaffronCityPokefanMText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronCityPokefanMScript_ReturnedMachinePart::
	message SaffronCityPokefanMText_ReturnedMachinePart
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronCityPokefanMText:
	.string "You came out from\n"
	.string "JOHTO?\p"
	.string "You can zip back\n"
	.string "home if the MAGNET\l"
	.string "TRAIN's running.$"

SaffronCityPokefanMText_ReturnedMachinePart:
	.string "You came out from\n"
	.string "JOHTO?\p"
	.string "You can zip back\n"
	.string "home by hopping on\l"
	.string "the MAGNET TRAIN.$"

SaffronCityFisherScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, SaffronCityFisherScript_ReturnedMachinePart
	message SaffronCityFisherText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronCityFisherScript_ReturnedMachinePart::
	message SaffronCityFisherText_ReturnedMachinePart
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronCityFisherText:
	.string "Chew… Chew…\p"
	.string "I hear there's big\n"
	.string "trouble brewing at\l"
	.string "the POWER PLANT.\p"
	.string "Chew… Chew…$"

SaffronCityFisherText_ReturnedMachinePart:
	.string "Chew… Chew…\p"
	.string "I hear there was\n"
	.string "big trouble at the\l"
	.string "POWER PLANT.\p"
	.string "Chew… Chew…\n"
	.string "Haaah, I'm full!$"

SaffronCityCooltrainerMScript_Text_0:
	.string "I went to the GYM,\n"
	.string "raring for battles\l"
	.string "against trainers…\p"
	.string "It turns out, I\n"
	.string "stumbled into the\p"
	.string "unused GYM next\n"
	.string "door.\p"
	.string "Boy, I was pretty\n"
	.string "embarrassed.$"

SaffronCityCooltrainerFScript_Text_0:
	.string "This is SILPH CO.,\n"
	.string "famous for POKéMON\l"
	.string "merchandise.\p"
	.string "In the past, TEAM\n"
	.string "ROCKET wanted the\p"
	.string "company because of\n"
	.string "that.$"

SaffronCityYoungster1Script_Text_0:
	.string "Going into an\n"
	.string "alley for the\p"
	.string "first time makes\n"
	.string "me sorta anxious.$"

SaffronCityYoungster2Script_Text_0:
	.string "There's a place\n"
	.string "called TRAINER\p"
	.string "HOUSE in VIRIDIAN\n"
	.string "where trainers\p"
	.string "gather from all\n"
	.string "over the place.$"

SaffronCityLass2Script_Text_0:
	.string "Our city was\n"
	.string "featured on a\l"
	.string "radio program.\p"
	.string "It's nice to hear\n"
	.string "praise for your\p"
	.string "city, but it's a\n"
	.string "bit embarrassing\l"
	.string "too.$"

SaffronCitySign_Text_0:
	.string "SAFFRON CITY\p"
	.string "Shining, Golden\n"
	.string "Land of Commerce$"

SaffronGymSign_Text_0:
	.string "SAFFRON CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: SABRINA\p"
	.string "The Master of\n"
	.string "Psychic POKéMON!$"

FightingDojoSign_Text_0:
	.string "Everyone Welcome!\n"
	.string "FIGHTING DOJO$"

SilphCoSign_Text_0:
	.string "SILPH CO.\n"
	.string "OFFICE BUILDING$"

MrPsychicsHouseSign_Text_0:
	.string "MR.PSYCHIC'S\n"
	.string "HOUSE$"

SaffronCityMagnetTrainStationSign_Text_0:
	.string "SAFFRON CITY\n"
	.string "MAGNET TRAIN\l"
	.string "STATION$"

SaffronCityPokecenterSign_Text_0:
	.string "Heal Your POKéMON!\n"
	.string "POKéMON CENTER$"

SaffronCityMartSign_Text_0:
	.string "For All Your\n"
	.string "POKéMON Needs\p"
	.string "POKéMON MART$"
