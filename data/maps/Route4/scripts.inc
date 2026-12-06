Route4_MapScripts::
	.byte 0


Route4HPUp::
	finditem ITEM_HP_UP
	return


MtMoonSquareSign::
	msgbox Route4_Text_MtMoonSquareSignText, MSGBOX_SIGN
	return


Route4_TrainerBirdKeeperHank::
	trainerbattle_single TRAINER_BIRD_KEEPER_HANK, Route4_BirdKeeperHankSeenText, Route4_BirdKeeperHankBeatenText
	goto Route4_TrainerBirdKeeperHank_Script



Route4_TrainerBirdKeeperHank_Script::
	message Route4_BirdKeeperHankAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route4_TrainerPicnickerHope::
	trainerbattle_single TRAINER_PICNICKER_HOPE, Route4_PicnickerHopeSeenText, Route4_PicnickerHopeBeatenText
	goto Route4_TrainerPicnickerHope_Script



Route4_TrainerPicnickerHope_Script::
	message Route4_PicnickerHopeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route4_TrainerPicnickerSharon::
	trainerbattle_single TRAINER_PICNICKER_SHARON, Route4_PicnickerSharonSeenText, Route4_PicnickerSharonBeatenText
	goto Route4_TrainerPicnickerSharon_Script



Route4_TrainerPicnickerSharon_Script::
	message Route4_PicnickerSharonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
