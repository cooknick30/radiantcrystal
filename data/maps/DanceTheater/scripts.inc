DanceTheater_MapScripts::
	.byte 0


DanceTheaterCooltrainerMScript::
	msgbox DanceTheater_Text_DanceTheaterCooltrainerMText, MSGBOX_NPC
	return


DanceTheaterGrannyScript::
	msgbox DanceTheater_Text_DanceTheaterGrannyText, MSGBOX_NPC
	return


DanceTheaterFancyPanel::
	msgbox DanceTheater_Text_DanceTheaterFancyPanelText, MSGBOX_SIGN
	return


DanceTheater_TrainerKimonoGirlNaoko::
	trainerbattle_single TRAINER_KIMONO_GIRL_NAOKO, DanceTheater_KimonoGirlNaokoSeenText, DanceTheater_KimonoGirlNaokoBeatenText
	goto DanceTheater_TrainerKimonoGirlNaoko_Script



DanceTheater_TrainerKimonoGirlNaoko_Script::
	message DanceTheater_KimonoGirlNaokoAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DanceTheater_TrainerKimonoGirlSayo::
	trainerbattle_single TRAINER_KIMONO_GIRL_SAYO, DanceTheater_KimonoGirlSayoSeenText, DanceTheater_KimonoGirlSayoBeatenText
	goto DanceTheater_TrainerKimonoGirlSayo_Script



DanceTheater_TrainerKimonoGirlSayo_Script::
	message DanceTheater_KimonoGirlSayoAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DanceTheater_TrainerKimonoGirlZuki::
	trainerbattle_single TRAINER_KIMONO_GIRL_ZUKI, DanceTheater_KimonoGirlZukiSeenText, DanceTheater_KimonoGirlZukiBeatenText
	goto DanceTheater_TrainerKimonoGirlZuki_Script



DanceTheater_TrainerKimonoGirlZuki_Script::
	message DanceTheater_KimonoGirlZukiAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DanceTheater_TrainerKimonoGirlKuni::
	trainerbattle_single TRAINER_KIMONO_GIRL_KUNI, DanceTheater_KimonoGirlKuniSeenText, DanceTheater_KimonoGirlKuniBeatenText
	goto DanceTheater_TrainerKimonoGirlKuni_Script



DanceTheater_TrainerKimonoGirlKuni_Script::
	message DanceTheater_KimonoGirlKuniAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DanceTheater_TrainerKimonoGirlMiki::
	trainerbattle_single TRAINER_KIMONO_GIRL_MIKI, DanceTheater_KimonoGirlMikiSeenText, DanceTheater_KimonoGirlMikiBeatenText
	goto DanceTheater_TrainerKimonoGirlMiki_Script



DanceTheater_TrainerKimonoGirlMiki_Script::
	message DanceTheater_KimonoGirlMikiAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DanceTheaterSurfGuy::
	lock
	faceplayer
	message DanceTheater_SurfGuyNeverLeftAScratchText
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_GOT_HM03_SURF, DanceTheater_SurfGuyAlreadyGaveSurf
	goto_if_not_defeated TRAINER_KIMONO_GIRL_NAOKO, DanceTheaterSurfGuy_KimonoGirlsUndefeated
	goto_if_not_defeated TRAINER_KIMONO_GIRL_SAYO, DanceTheaterSurfGuy_KimonoGirlsUndefeated
	goto_if_not_defeated TRAINER_KIMONO_GIRL_ZUKI, DanceTheaterSurfGuy_KimonoGirlsUndefeated
	goto_if_not_defeated TRAINER_KIMONO_GIRL_KUNI, DanceTheaterSurfGuy_KimonoGirlsUndefeated
	goto_if_not_defeated TRAINER_KIMONO_GIRL_MIKI, DanceTheaterSurfGuy_KimonoGirlsUndefeated
	goto DanceTheaterSurfGuy_GetSurf


DanceTheater_SurfGuyAlreadyGaveSurf::
	message DanceTheater_SurfGuyElegantKimonoGirlsText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DanceTheaterSurfGuy_KimonoGirlsUndefeated::
	checkplayergender
	compare VAR_RESULT, FALSE
	goto_if_ne DanceTheaterSurfGuy_PlayerIsFemale
	message DanceTheater_SurfGuyLadGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

DanceTheaterSurfGuy_GetSurf::
	message DanceTheater_SurfGuyLikeADanceText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HM03_SURF, 1
	setflag FLAG_GOT_HM03_SURF
	message DanceTheater_SurfGuySurfExplanationText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


DanceTheaterSurfGuy_PlayerIsFemale::
	message DanceTheater_SurfGuyLassieGiftText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end





DanceTheaterRhydon::
	lock
	message DanceTheater_RhydonText
	waitmessage
	playmoncry SPECIES_RHYDON, 0
	waitbuttonpress
	closemessage
	releaseall
	end
