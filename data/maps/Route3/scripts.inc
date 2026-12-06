Route3_MapScripts::
	.byte 0


Route3MtMoonSquareSign::
	msgbox Route3_Text_Route3MtMoonSquareSignText, MSGBOX_SIGN
	return


Route3_TrainerFirebreatherOtis::
	trainerbattle_single TRAINER_FIREBREATHER_OTIS, Route3_FirebreatherOtisSeenText, Route3_FirebreatherOtisBeatenText
	goto Route3_TrainerFirebreatherOtis_Script



Route3_TrainerFirebreatherOtis_Script::
	message Route3_FirebreatherOtisAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route3_TrainerYoungsterWarren::
	trainerbattle_single TRAINER_YOUNGSTER_WARREN, Route3_YoungsterWarrenSeenText, Route3_YoungsterWarrenBeatenText
	goto Route3_TrainerYoungsterWarren_Script



Route3_TrainerYoungsterWarren_Script::
	message Route3_YoungsterWarrenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route3_TrainerYoungsterJimmy::
	trainerbattle_single TRAINER_YOUNGSTER_JIMMY, Route3_YoungsterJimmySeenText, Route3_YoungsterJimmyBeatenText
	goto Route3_TrainerYoungsterJimmy_Script



Route3_TrainerYoungsterJimmy_Script::
	message Route3_YoungsterJimmyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route3_TrainerFirebreatherBurt::
	trainerbattle_single TRAINER_FIREBREATHER_BURT, Route3_FirebreatherBurtSeenText, Route3_FirebreatherBurtBeatenText
	goto Route3_TrainerFirebreatherBurt_Script



Route3_TrainerFirebreatherBurt_Script::
	message Route3_FirebreatherBurtAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
