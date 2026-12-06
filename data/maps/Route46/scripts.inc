Route46_MapScripts::
	.byte 0


Route46FruitTree1::
	setvar VAR_0x8004, 4
	goto Crystal_EventScript_FruitTree
	return


Route46FruitTree2::
	setvar VAR_0x8004, 10
	goto Crystal_EventScript_FruitTree
	return


Route46XSpeed::
	finditem ITEM_X_SPEED
	return


Route46Sign::
	msgbox Route46_Text_Route46SignText, MSGBOX_SIGN
	return


Route46_TrainerHikerBailey::
	trainerbattle_single TRAINER_BAILEY, Route46_HikerBaileySeenText, Route46_HikerBaileyBeatenText
	goto Route46_TrainerHikerBailey_Script



Route46_TrainerHikerBailey_Script::
	message Route46_HikerBaileyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route46_TrainerCamperTed::
	trainerbattle_single TRAINER_TED, Route46_CamperTedSeenText, Route46_CamperTedBeatenText
	goto Route46_TrainerCamperTed_Script



Route46_TrainerCamperTed_Script::
	message Route46_CamperTedAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route46_TrainerPicnickerErin1::
	trainerbattle_single TRAINER_ERIN, Route46_PicnickerErin1SeenText, Route46_PicnickerErin1BeatenText
	goto Route46_TrainerPicnickerErin1_Script



Route46_TrainerPicnickerErin1_Script::
	setvar VAR_0x8008, 16
	call CrystalPhoneRematchNpcScript
	releaseall
	end
