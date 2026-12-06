Route39_MapScripts::
	.byte 0


Route39FruitTree::
	setvar VAR_0x8004, 15
	goto Crystal_EventScript_FruitTree
	return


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
	setvar VAR_0x8008, CRYSTAL_PHONE_GIFT_DEREK
	call CrystalPhoneGiftNpcScript
	releaseall
	end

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
