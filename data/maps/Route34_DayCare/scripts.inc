Route34_DayCare_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DayCare_EngineTransition
	.byte 0


DayCareEggCheckCallback_Callback::
	goto_if_set FLAG_ENGINE_DAY_CARE_MAN_HAS_EGG, DayCareEggCheckCallback_PutDayCareManOutside_Callback
	clearflag FLAG_DAY_CARE_MAN_IN_DAY_CARE
	setflag FLAG_DAY_CARE_MAN_ON_ROUTE_34
	end

DayCareEggCheckCallback_PutDayCareManOutside_Callback::
	setflag FLAG_DAY_CARE_MAN_IN_DAY_CARE
	clearflag FLAG_DAY_CARE_MAN_ON_ROUTE_34
	end

DayCare_EngineTransition::
	call Route34_DayCare_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION
	goto DayCareEggCheckCallback_Callback

DayCareManScript_Inside::
	lock
	faceplayer
	goto_if_set FLAG_GOT_ODD_EGG, DayCareManScript_Inside_AlreadyHaveOddEgg
	message DayCareManText_GiveOddEgg
	waitmessage
	waitbuttonpress
	closemessage
	getpartysize
	compare VAR_RESULT, 6
	goto_if_eq DayCareManScript_Inside_PartyFull
	@ TODO: special GiveOddEgg
	message DayCareText_GotOddEgg
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	message DayCareText_DescribeOddEgg
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_GOT_ODD_EGG
	releaseall
	end

DayCareManScript_Inside_AlreadyHaveOddEgg::
	@ TODO: special DayCareMan
	waitbuttonpress
	closemessage
	releaseall
	end

DayCareManText_GiveOddEgg:
	.string "I'm the DAY-CARE\n"
	.string "MAN.\p"
	.string "Do you know about\n"
	.string "EGGS?\p"
	.string "I was raising\n"
	.string "POKéMON with my\l"
	.string "wife, you see.\p"
	.string "We were shocked to\n"
	.string "find an EGG!\p"
	.string "How incredible is\n"
	.string "that?\p"
	.string "Well, wouldn't you\n"
	.string "like this EGG?\p"
	.string "Then fine, this is\n"
	.string "yours to keep!$"

DayCareManScript_Inside_PartyFull::
	message DayCareText_PartyFull
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DayCareText_GotOddEgg:
	.string "{PLAYER} received\n"
	.string "ODD EGG!$"

DayCareText_DescribeOddEgg:
	.string "I found that when\n"
	.string "I was caring for\p"
	.string "someone's POKéMON\n"
	.string "before.\p"
	.string "But the trainer\n"
	.string "didn't want the\p"
	.string "EGG, so I'd kept\n"
	.string "it around.$"

DayCareText_PartyFull:
	.string "You've no room for\n"
	.string "this.$"

DayCareLadyScript::
	lock
	faceplayer
	goto_if_set FLAG_ENGINE_DAY_CARE_MAN_HAS_EGG, DayCareLadyScript_HusbandWasLookingForYou
	@ TODO: special DayCareLady
	waitbuttonpress
	closemessage
	releaseall
	end

DayCareLadyScript_HusbandWasLookingForYou::
	message DayCare_Text_GrampsLookingForYou
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DayCare_Text_GrampsLookingForYou:
	.string "Gramps was looking\n"
	.string "for you.$"

DayCareBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
