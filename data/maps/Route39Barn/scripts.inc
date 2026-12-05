Route39Barn_MapScripts::
	.byte 0


Route39BarnTwin1Script::
	lock
	faceplayer
	goto_if_set FLAG_HEALED_MOOMOO, Route39BarnTwin1Script_FeedingMooMoo
	message Route39BarnTwinMoomooIsSickText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_EAST
	releaseall
	end

Route39BarnTwin1Script_FeedingMooMoo::
	message Route39BarnTwinWereFeedingMoomooText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_EAST
	releaseall
	end

Route39BarnTwinMoomooIsSickText:
	.string "MOOMOO is sick…\p"
	.string "She needs lots of\n"
	.string "BERRIES.$"

Route39BarnTwinWereFeedingMoomooText:
	.string "We're feeding\n"
	.string "MOOMOO!$"

Route39BarnTwin2Script::
	lock
	faceplayer
	goto_if_set FLAG_HEALED_MOOMOO, Route39BarnTwin2Script_FeedingMooMoo
	message Route39BarnTwinMoomooIsSickText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 2, DIR_WEST
	releaseall
	end

Route39BarnTwin2Script_FeedingMooMoo::
	message Route39BarnTwinWereFeedingMoomooText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 2, DIR_WEST
	releaseall
	end

Route39Barn_MoomooScript::
	lock
	goto_if_set FLAG_HEALED_MOOMOO, Route39Barn_MoomooScript_HappyCow
	message Route39Barn_MoomooWeakMooText
	waitmessage
	setvar VAR_RESULT, 241
	waitmoncry
	waitbuttonpress
	message Route39BarnItsCryIsWeakText
	waitmessage
	goto_if_set FLAG_TALKED_TO_FARMER_ABOUT_MOOMOO, Route39Barn_MoomooScript_GiveBerry
	waitbuttonpress
	closemessage
	releaseall
	end

Route39Barn_MoomooScript_HappyCow::
	message Route39Barn_MoomooHappyMooText
	waitmessage
	playmoncry SPECIES_MILTANK, 0
	waitbuttonpress
	closemessage
	releaseall
	end

Route39Barn_MoomooWeakMooText:
	.string "MILTANK: …Moo…$"

Route39BarnItsCryIsWeakText:
	.string "Its cry is weak…$"

Route39Barn_MoomooScript_GiveBerry::
	waitbuttonpress
	message Route39BarnAskGiveBerryText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route39Barn_MoomooScript_Refused
	checkitem ITEM_BERRY, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route39Barn_MoomooScript_NoBerriesInBag
	removeitem ITEM_BERRY, 1
	copyvar VAR_RESULT, VAR_CRYSTAL_MOO_MOO_BERRIES
	addvar VAR_RESULT, 1
	copyvar VAR_CRYSTAL_MOO_MOO_BERRIES, VAR_RESULT
	compare VAR_RESULT, 3
	goto_if_eq Route39Barn_MoomooScript_ThreeBerries
	compare VAR_RESULT, 5
	goto_if_eq Route39Barn_MoomooScript_FiveBerries
	compare VAR_RESULT, 7
	goto_if_eq Route39Barn_MoomooScript_SevenBerries
	message Route39BarnGaveBerryText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39Barn_MoomooHappyMooText:
	.string "MILTANK: Mooo!$"

Route39BarnAskGiveBerryText:
	.string "Give a BERRY to\n"
	.string "MILTANK?$"

Route39Barn_MoomooScript_Refused::
	message Route39BarnRefusedBerryText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39Barn_MoomooScript_NoBerriesInBag::
	message Route39BarnNoBerriesText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39Barn_MoomooScript_ThreeBerries::
	message Route39BarnGaveBerryText
	waitmessage
	waitbuttonpress
	message Route39BarnLittleHealthierText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39Barn_MoomooScript_FiveBerries::
	message Route39BarnGaveBerryText
	waitmessage
	waitbuttonpress
	message Route39BarnQuiteHealthyText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39Barn_MoomooScript_SevenBerries::
	playbgm MUS_HEAL, FALSE
	message Route39BarnGaveBerryText
	waitmessage
	delay 120
	waitbuttonpress
	fadedefaultbgm
	message Route39BarnTotallyHealthyText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_HEALED_MOOMOO
	releaseall
	end

Route39BarnGaveBerryText:
	.string "{PLAYER} gave a\n"
	.string "BERRY to MILTANK.$"

Route39BarnRefusedBerryText:
	.string "{PLAYER} wouldn't\n"
	.string "give a BERRY.\p"
	.string "MILTANK looks sad.$"

Route39BarnNoBerriesText:
	.string "{PLAYER} has no\n"
	.string "BERRIES…$"

Route39BarnLittleHealthierText:
	.string "MILTANK became a\n"
	.string "little healthier!$"

Route39BarnQuiteHealthyText:
	.string "MILTANK became\n"
	.string "quite healthy!$"

Route39BarnTotallyHealthyText:
	.string "MILTANK became\n"
	.string "totally healthy!$"
