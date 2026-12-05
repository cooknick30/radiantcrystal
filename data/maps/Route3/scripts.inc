Route3_MapScripts::
	.byte 0


Route3MtMoonSquareSign::
	msgbox Route3MtMoonSquareSign_Text_0, MSGBOX_SIGN
	return


Route3_TrainerFirebreatherOtis::
	trainerbattle_single TRAINER_FIREBREATHER_OTIS, Route3_FirebreatherOtisSeenText, Route3_FirebreatherOtisBeatenText
	goto Route3_TrainerFirebreatherOtis_Script

Route3_FirebreatherOtisSeenText:
	.string "Ah! The weather's\n"
	.string "as fine as ever.$"

Route3_FirebreatherOtisBeatenText:
	.string "It's sunny, but\n"
	.string "I'm all wet…$"

Route3_TrainerFirebreatherOtis_Script::
	message Route3_FirebreatherOtisAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route3_FirebreatherOtisAfterBattleText:
	.string "When it rains,\n"
	.string "it's hard to get\l"
	.string "ignition…$"

Route3_TrainerYoungsterWarren::
	trainerbattle_single TRAINER_YOUNGSTER_WARREN, Route3_YoungsterWarrenSeenText, Route3_YoungsterWarrenBeatenText
	goto Route3_TrainerYoungsterWarren_Script

Route3_YoungsterWarrenSeenText:
	.string "Hmmm… I don't know\n"
	.string "what to do…$"

Route3_YoungsterWarrenBeatenText:
	.string "I knew I'd lose…$"

Route3_TrainerYoungsterWarren_Script::
	message Route3_YoungsterWarrenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route3_YoungsterWarrenAfterBattleText:
	.string "You looked strong.\p"
	.string "I was afraid to\n"
	.string "take you on…$"

Route3_TrainerYoungsterJimmy::
	trainerbattle_single TRAINER_YOUNGSTER_JIMMY, Route3_YoungsterJimmySeenText, Route3_YoungsterJimmyBeatenText
	goto Route3_TrainerYoungsterJimmy_Script

Route3_YoungsterJimmySeenText:
	.string "I can run like the\n"
	.string "wind!$"

Route3_YoungsterJimmyBeatenText:
	.string "Blown away!$"

Route3_TrainerYoungsterJimmy_Script::
	message Route3_YoungsterJimmyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route3_YoungsterJimmyAfterBattleText:
	.string "I wear shorts the\n"
	.string "whole year round.\p"
	.string "That's my fashion\n"
	.string "policy.$"

Route3_TrainerFirebreatherBurt::
	trainerbattle_single TRAINER_FIREBREATHER_BURT, Route3_FirebreatherBurtSeenText, Route3_FirebreatherBurtBeatenText
	goto Route3_TrainerFirebreatherBurt_Script

Route3_FirebreatherBurtSeenText:
	.string "Step right up and\n"
	.string "take a look!$"

Route3_FirebreatherBurtBeatenText:
	.string "Yow! That's hot!$"

Route3_TrainerFirebreatherBurt_Script::
	message Route3_FirebreatherBurtAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route3_FirebreatherBurtAfterBattleText:
	.string "The greatest fire-\n"
	.string "breather in KANTO,\l"
	.string "that's me.\p"
	.string "But not the best\n"
	.string "trainer…$"

Route3MtMoonSquareSign_Text_0:
	.string "MT.MOON SQUARE\p"
	.string "Just go up the\n"
	.string "stairs.$"
