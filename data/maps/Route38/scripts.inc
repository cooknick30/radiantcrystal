Route38_MapScripts::
	.byte 0


Route38FruitTree::
	setvar VAR_0x8004, 3
	goto Crystal_EventScript_FruitTree
	return


Route38Sign::
	msgbox Route38_Text_Route38SignText, MSGBOX_SIGN
	return


Route38TrainerTips::
	msgbox Route38_Text_Route38TrainerTipsText, MSGBOX_SIGN
	return


Route38_TrainerSchoolboyChad1::
	trainerbattle_single TRAINER_SCHOOLBOY_CHAD_1, Route38_SchoolboyChad1SeenText, Route38_SchoolboyChad1BeatenText
	goto Route38_TrainerSchoolboyChad1_Script



Route38_TrainerSchoolboyChad1_Script::
	setvar VAR_0x8008, 9
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route38_TrainerLassDana1::
	trainerbattle_single TRAINER_LASS_DANA_1, Route38_LassDana1SeenText, Route38_LassDana1BeatenText
	goto Route38_TrainerLassDana1_Script



Route38_TrainerLassDana1_Script::
	setvar VAR_0x8008, 8
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route38_TrainerBirdKeeperToby::
	trainerbattle_single TRAINER_BIRD_KEEPER_TOBY, Route38_BirdKeeperTobySeenText, Route38_BirdKeeperTobyBeatenText
	goto Route38_TrainerBirdKeeperToby_Script



Route38_TrainerBirdKeeperToby_Script::
	message Route38_BirdKeeperTobyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route38_TrainerBeautyValerie::
	trainerbattle_single TRAINER_BEAUTY_VALERIE, Route38_BeautyValerieSeenText, Route38_BeautyValerieBeatenText
	goto Route38_TrainerBeautyValerie_Script



Route38_TrainerBeautyValerie_Script::
	message Route38_BeautyValerieAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route38_TrainerSailorHarry::
	trainerbattle_single TRAINER_SAILOR_HARRY, Route38_SailorHarrySeenText, Route38_SailorHarryBeatenText
	goto Route38_TrainerSailorHarry_Script



Route38_TrainerSailorHarry_Script::
	message Route38_SailorHarryAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route38_TrainerBeautyOlivia::
	trainerbattle_single TRAINER_BEAUTY_OLIVIA, Route38_BeautyOliviaSeenText, Route38_BeautyOliviaBeatenText
	goto Route38_TrainerBeautyOlivia_Script



Route38_TrainerBeautyOlivia_Script::
	message Route38_BeautyOliviaAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
