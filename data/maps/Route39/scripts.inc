Route39_MapScripts::
	.byte 0


Route39TrainerTips::
	msgbox Route39_Text_Route39TrainerTipsText, MSGBOX_SIGN
	return


MoomooFarmSign::
	msgbox Route39_Text_MoomooFarmSignText, MSGBOX_SIGN
	return


Route39Sign::
	msgbox Route39_Text_Route39SignText, MSGBOX_SIGN
	return


Route39_TrainerSailorEugene::
	trainerbattle_single TRAINER_SAILOR_EUGENE, Route39_SailorEugeneSeenText, Route39_SailorEugeneBeatenText
	goto Route39_TrainerSailorEugene_Script



Route39_TrainerSailorEugene_Script::
	message Route39_SailorEugeneAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route39_TrainerPokefanmDerek::
	trainerbattle_single TRAINER_POKEFAN_M_DEREK_1, Route39_PokefanmDerekSeenText, Route39_PokefanmDerekBeatenText
	goto Route39_TrainerPokefanmDerek_Script



Route39_TrainerPokefanmDerek_Script::
	@ TODO: loadvar VAR_CALLERID, PHONE_POKEFANM_DEREK
	goto_if_set FLAG_ENGINE_DEREK_HAS_NUGGET, Route39_TrainerPokefanmDerek_HasNugget
	@ TODO: checkcellnum PHONE_POKEFANM_DEREK
	goto_if_set FLAG_ENGINE_DEREK_HAS_NUGGET, Route39_TrainerPokefanmDerek_NumberAccepted
	@ TODO: checkpoke PIKACHU
	goto_if_unset FLAG_ENGINE_DEREK_HAS_NUGGET, Route39_TrainerPokefanmDerek_WantsPikachu
	goto_if_set FLAG_DEREK_ASKED_FOR_PHONE_NUMBER, Route39_TrainerPokefanmDerek_AskedAlready
	message Route39_PokefanMDerekText_NotBragging
	waitmessage
	waitbuttonpress
	setflag FLAG_DEREK_ASKED_FOR_PHONE_NUMBER
	call Route39_TrainerPokefanmDerek_AskNumber1_Call
	goto Route39_TrainerPokefanmDerek_AskForNumber

Route39_TrainerPokefanmDerek_HasNugget::
	call Route39_TrainerPokefanmDerek_Gift_Call
	giveitem ITEM_NUGGET, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route39_TrainerPokefanmDerek_NoRoom
	clearflag FLAG_ENGINE_DEREK_HAS_NUGGET
	goto Route39_TrainerPokefanmDerek_NumberAccepted

Route39_TrainerPokefanmDerek_NumberAccepted::
	goto Crystal_Std_NumberAcceptedMScript

Route39_TrainerPokefanmDerek_WantsPikachu::
	message Route39_PokefanMDerekPikachuIsItText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39_TrainerPokefanmDerek_AskedAlready::
	call Route39_TrainerPokefanmDerek_AskNumber2_Call
	goto Route39_TrainerPokefanmDerek_AskForNumber


Route39_TrainerPokefanmDerek_AskNumber1_Call::
	goto Crystal_Std_AskNumber1MScript_Call

Route39_TrainerName_DEREK1:
	.string "DEREK$"

Route39_TrainerPokefanmDerek_AskForNumber::
	@ TODO: askforphonenumber PHONE_POKEFANM_DEREK
	compare VAR_RESULT, 1
	goto_if_eq Route39_TrainerPokefanmDerek_PhoneFull
	compare VAR_RESULT, 2
	goto_if_eq Route39_TrainerPokefanmDerek_NumberDeclined
	bufferstring 0, Route39_TrainerName_DEREK1
	call Route39_TrainerPokefanmDerek_RegisteredNumber_Call
	goto Route39_TrainerPokefanmDerek_NumberAccepted

Route39_TrainerPokefanmDerek_Gift_Call::
	goto Crystal_Std_GiftMScript_Call

Route39_TrainerPokefanmDerek_NoRoom::
	goto Route39_TrainerPokefanmDerek_PackFull


Route39_TrainerPokefanmDerek_AskNumber2_Call::
	goto Crystal_Std_AskNumber2MScript_Call

Route39_TrainerPokefanmDerek_PhoneFull::
	goto Crystal_Std_PhoneFullMScript

Route39_TrainerPokefanmDerek_NumberDeclined::
	goto Crystal_Std_NumberDeclinedMScript

Route39_TrainerPokefanmDerek_RegisteredNumber_Call::
	goto Crystal_Std_RegisteredNumberMScript_Call

Route39_TrainerPokefanmDerek_PackFull::
	goto Crystal_Std_PackFullMScript

Route39_TrainerPokefanfRuth::
	trainerbattle_single TRAINER_POKEFAN_F_RUTH, Route39_PokefanfRuthSeenText, Route39_PokefanfRuthBeatenText
	goto Route39_TrainerPokefanfRuth_Script



Route39_TrainerPokefanfRuth_Script::
	message Route39_PokefanfRuthAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route39Miltank::
	lock
	message Route39MiltankText
	waitmessage
	playmoncry SPECIES_MILTANK, 0
	waitbuttonpress
	closemessage
	releaseall
	end


Route39_TrainerPsychicNorman::
	trainerbattle_single TRAINER_PSYCHIC_NORMAN, Route39_PsychicNormanSeenText, Route39_PsychicNormanBeatenText
	goto Route39_TrainerPsychicNorman_Script



Route39_TrainerPsychicNorman_Script::
	message Route39_PsychicNormanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route39_TrainerPokefanfJaime::
	lock
	faceplayer
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_NIGHT
	goto_if_ne Route39_TrainerPokefanfJaime_NotNight
	goto_if_set FLAG_BEAT_POKEFANF_JAIME, Route39_TrainerPokefanfJaime_Beaten
	message Route39_PokefanfJaimeSeenText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_POKEFAN_F_JAIME, Route39_PokefanfJaimeBeatenText
	setflag FLAG_BEAT_POKEFANF_JAIME
	closemessage
	releaseall
	end

Route39_TrainerPokefanfJaime_NotNight::
	message Route39_PokefanfJaimeHopeItGetsDarkText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route39_TrainerPokefanfJaime_Beaten::
	message Route39_PokefanfJaimeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
