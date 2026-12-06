Route11_MapScripts::
	.byte 0


Route11FruitTree::
	setvar VAR_0x8004, 24
	goto Crystal_EventScript_FruitTree
	return


Route11Sign::
	msgbox Route11_Text_Route11SignText, MSGBOX_SIGN
	return


Route11_TrainerYoungsterOwen::
	trainerbattle_single TRAINER_YOUNGSTER_OWEN, Route11_YoungsterOwenSeenText, Route11_YoungsterOwenBeatenText
	goto Route11_TrainerYoungsterOwen_Script



Route11_TrainerYoungsterOwen_Script::
	message Route11_YoungsterOwenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route11_TrainerYoungsterJason::
	trainerbattle_single TRAINER_YOUNGSTER_JASON, Route11_YoungsterJasonSeenText, Route11_YoungsterJasonBeatenText
	goto Route11_TrainerYoungsterJason_Script



Route11_TrainerYoungsterJason_Script::
	message Route11_YoungsterJasonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route11_TrainerPsychicHerman::
	trainerbattle_single TRAINER_PSYCHIC_HERMAN, Route11_PsychicHermanSeenText, Route11_PsychicHermanBeatenText
	goto Route11_TrainerPsychicHerman_Script



Route11_TrainerPsychicHerman_Script::
	message Route11_PsychicHermanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route11_TrainerPsychicFidel::
	trainerbattle_single TRAINER_PSYCHIC_FIDEL, Route11_PsychicFidelSeenText, Route11_PsychicFidelBeatenText
	goto Route11_TrainerPsychicFidel_Script



Route11_TrainerPsychicFidel_Script::
	message Route11_PsychicFidelAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
