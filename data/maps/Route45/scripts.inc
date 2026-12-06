Route45_MapScripts::
	.byte 0


Route45FruitTree::
	setvar VAR_0x8004, 12
	goto Crystal_EventScript_FruitTree
	return


Route45Nugget::
	finditem ITEM_NUGGET
	return


Route45Revive::
	finditem ITEM_REVIVE
	return


Route45Elixer::
	finditem ITEM_ELIXIR
	return


Route45MaxPotion::
	finditem ITEM_MAX_POTION
	return


Route45Sign::
	msgbox Route45_Text_Route45SignText, MSGBOX_SIGN
	return


Route45_TrainerHikerErik::
	trainerbattle_single TRAINER_HIKER_ERIK, Route45_HikerErikSeenText, Route45_HikerErikBeatenText
	goto Route45_TrainerHikerErik_Script



Route45_TrainerHikerErik_Script::
	message Route45_HikerErikAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route45_TrainerHikerMichael::
	trainerbattle_single TRAINER_HIKER_MICHAEL, Route45_HikerMichaelSeenText, Route45_HikerMichaelBeatenText
	goto Route45_TrainerHikerMichael_Script



Route45_TrainerHikerMichael_Script::
	message Route45_HikerMichaelAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route45_TrainerHikerParry::
	trainerbattle_single TRAINER_HIKER_PARRY_3, Route45_HikerParry3SeenText, Route45_HikerParry3BeatenText
	goto Route45_TrainerHikerParry_Script



Route45_TrainerHikerParry_Script::
	setvar VAR_0x8008, 15
	call CrystalPhoneRematchNpcScript
	releaseall
	end

Route45_TrainerHikerTimothy::
	trainerbattle_single TRAINER_HIKER_TIMOTHY, Route45_HikerTimothySeenText, Route45_HikerTimothyBeatenText
	goto Route45_TrainerHikerTimothy_Script



Route45_TrainerHikerTimothy_Script::
	message Route45_HikerTimothyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route45_TrainerBlackbeltKenji::
	trainerbattle_single TRAINER_BLACKBELT_KENJI_3, Route45_BlackbeltKenji3SeenText, Route45_BlackbeltKenji3BeatenText
	goto Route45_TrainerBlackbeltKenji_Script



Route45_TrainerBlackbeltKenji_Script::
	setvar VAR_0x8008, CRYSTAL_PHONE_GIFT_KENJI
	call CrystalPhoneGiftNpcScript
	releaseall
	end

Route45_TrainerCooltrainermRyan::
	trainerbattle_single TRAINER_COOLTRAINER_M_RYAN, Route45_CooltrainermRyanSeenText, Route45_CooltrainermRyanBeatenText
	goto Route45_TrainerCooltrainermRyan_Script



Route45_TrainerCooltrainermRyan_Script::
	message Route45_CooltrainermRyanAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route45_TrainerCooltrainerfKelly::
	trainerbattle_single TRAINER_COOLTRAINER_F_KELLY, Route45_CooltrainerfKellySeenText, Route45_CooltrainerfKellyBeatenText
	goto Route45_TrainerCooltrainerfKelly_Script



Route45_TrainerCooltrainerfKelly_Script::
	message Route45_CooltrainerfKellyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route45_TrainerCamperQuentin::
	lock
	faceplayer
	goto_if_set FLAG_BEAT_CAMPER_QUENTIN, Route45_TrainerCamperQuentin_Defeated
	message Route45_CamperQuentinSeenText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_CAMPER_QUENTIN, Route45_CamperQuentinBeatenText
	setflag FLAG_BEAT_CAMPER_QUENTIN
	closemessage
	releaseall
	end

Route45_TrainerCamperQuentin_Defeated::
	message Route45_CamperQuentinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
