Route40_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route40MonicaCallback_Callback
	.byte 0


Route40Lass1Script::
	msgbox Route40_Text_Route40Lass1Text, MSGBOX_NPC
	return


Route40Lass2Script::
	msgbox Route40_Text_Route40Lass2Text, MSGBOX_NPC
	return


Route40StandingYoungsterScript::
	msgbox Route40_Text_Route40StandingYoungsterText, MSGBOX_NPC
	return


Route40Sign::
	msgbox Route40_Text_Route40SignText, MSGBOX_SIGN
	return


Route40MonicaCallback_Callback::
	clearflag FLAG_BATTLE_TOWER_OPEN_CIVILIANS
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 1
	goto_if_eq Route40MonicaCallback_MonicaAppears_Callback
	setflag FLAG_ROUTE_40_MONICA_OF_MONDAY
	end

Route40MonicaCallback_MonicaAppears_Callback::
	clearflag FLAG_ROUTE_40_MONICA_OF_MONDAY
	end

Route40_TrainerSwimmermSimon::
	trainerbattle_single TRAINER_SWIMMER_M_SIMON, Route40_SwimmermSimonSeenText, Route40_SwimmermSimonBeatenText
	goto Route40_TrainerSwimmermSimon_Script



Route40_TrainerSwimmermSimon_Script::
	message Route40_SwimmermSimonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route40_TrainerSwimmermRandall::
	trainerbattle_single TRAINER_SWIMMER_M_RANDALL, Route40_SwimmermRandallSeenText, Route40_SwimmermRandallBeatenText
	goto Route40_TrainerSwimmermRandall_Script



Route40_TrainerSwimmermRandall_Script::
	message Route40_SwimmermRandallAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route40_TrainerSwimmerfElaine::
	trainerbattle_single TRAINER_SWIMMER_F_ELAINE, Route40_SwimmerfElaineSeenText, Route40_SwimmerfElaineBeatenText
	goto Route40_TrainerSwimmerfElaine_Script



Route40_TrainerSwimmerfElaine_Script::
	message Route40_SwimmerfElaineAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route40_TrainerSwimmerfPaula::
	trainerbattle_single TRAINER_SWIMMER_F_PAULA, Route40_SwimmerfPaulaSeenText, Route40_SwimmerfPaulaBeatenText
	goto Route40_TrainerSwimmerfPaula_Script



Route40_TrainerSwimmerfPaula_Script::
	message Route40_SwimmerfPaulaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route40Rock::
	lock
	goto Crystal_Std_SmashRockScript

Route40_MonicaScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SHARP_BEAK_FROM_MONICA, Route40_MonicaScript_Monday
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 1
	goto_if_ne Route40_MonicaScript_NotMonday
	goto_if_set FLAG_MET_MONICA_OF_MONDAY, Route40_MonicaScript_MetMonica
	message Route40_MeetMonicaText
	waitmessage
	waitbuttonpress
	setflag FLAG_MET_MONICA_OF_MONDAY
	goto Route40_MonicaScript_MetMonica

Route40_MonicaScript_Monday::
	message Route40_MonicaMondayText
	waitmessage
	waitbuttonpress
	goto Route40_MonicaScript_done

Route40_MonicaScript_NotMonday::
	message Route40_MonicaNotMondayText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route40_MonicaScript_MetMonica::
	message Route40_MonicaGivesGiftText
	waitmessage
	waitbuttonpress
	giveitem ITEM_SHARP_BEAK, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route40_MonicaScript_done
	setflag FLAG_GOT_SHARP_BEAK_FROM_MONICA
	message Route40_MonicaGaveGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



Route40_MonicaScript_done::
	closemessage
	releaseall
	end




Route40PokefanMScript::
	lock
	@ TODO(link): special CheckMobileAdapterStatusSpecial
	compare VAR_RESULT, FALSE
	goto_if_ne Route40PokefanMScript_mobile
	faceplayer
	message Route40PokefanMText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route40PokefanMScript_mobile::
	faceplayer
	message Route40PokefanMText_Mobile
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
