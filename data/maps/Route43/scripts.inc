Route43_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route43CheckIfRocketsScene_Callback
	.byte 0


Route43FruitTree::
	setvar VAR_0x8004, 8
	goto Crystal_EventScript_FruitTree
	return


Route43MaxEther::
	finditem ITEM_MAX_ETHER
	return


Route43Sign1::
	msgbox Route43_Text_Route43Sign1Text, MSGBOX_SIGN
	return


Route43Sign2::
	msgbox Route43_Text_Route43Sign2Text, MSGBOX_SIGN
	return


Route43TrainerTips::
	msgbox Route43_Text_Route43TrainerTipsText, MSGBOX_SIGN
	return


Route43CheckIfRocketsScene_Callback::
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, Route43CheckIfRocketsScene_NoRockets_Callback
	setvar VAR_SCENE_ROUTE_43_GATE, SCENE_ROUTE43GATE_ROCKET_SHAKEDOWN
	end

Route43CheckIfRocketsScene_NoRockets_Callback::
	setvar VAR_SCENE_ROUTE_43_GATE, SCENE_ROUTE43GATE_NOOP
	end

Route43_TrainerPokemaniacBen::
	trainerbattle_single TRAINER_POKEMANIAC_BEN, Route43_PokemaniacBenSeenText, Route43_PokemaniacBenBeatenText
	goto Route43_TrainerPokemaniacBen_Script



Route43_TrainerPokemaniacBen_Script::
	message Route43_PokemaniacBenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route43_TrainerPokemaniacBrent::
	trainerbattle_single TRAINER_POKEMANIAC_BRENT_1, Route43_PokemaniacBrentSeenText, Route43_PokemaniacBrentBeatenText
	goto Route43_TrainerPokemaniacBrent_Script



Route43_TrainerPokemaniacBrent_Script::
	setvar VAR_0x8008, 11
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route43_TrainerPokemaniacRon::
	trainerbattle_single TRAINER_POKEMANIAC_RON, Route43_PokemaniacRonSeenText, Route43_PokemaniacRonBeatenText
	goto Route43_TrainerPokemaniacRon_Script



Route43_TrainerPokemaniacRon_Script::
	message Route43_PokemaniacRonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route43_TrainerFisherMarvin::
	trainerbattle_single TRAINER_FISHER_MARVIN, Route43_FisherMarvinSeenText, Route43_FisherMarvinBeatenText
	goto Route43_TrainerFisherMarvin_Script



Route43_TrainerFisherMarvin_Script::
	message Route43_FisherMarvinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route43_TrainerPicnickerTiffany::
	trainerbattle_single TRAINER_PICNICKER_TIFFANY_3, Route43_PicnickerTiffanySeenText, Route43_PicnickerTiffanyBeatenText
	goto Route43_TrainerPicnickerTiffany_Script



Route43_TrainerPicnickerTiffany_Script::
	setvar VAR_0x8008, 12
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route43_TrainerCamperSpencer::
	trainerbattle_single TRAINER_CAMPER_SPENCER, Route43_CamperSpencerSeenText, Route43_CamperSpencerBeatenText
	goto Route43_TrainerCamperSpencer_Script



Route43_TrainerCamperSpencer_Script::
	message Route43_CamperSpencerAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
