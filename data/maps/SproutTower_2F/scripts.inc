SproutTower_2F_MapScripts::
	.byte 0


SproutTower2FXAccuracy::
	finditem ITEM_X_ACCURACY
	return


SproutTower2FStatue::
	msgbox SproutTower2F_Text_SproutTower2FStatueText, MSGBOX_SIGN
	return


SproutTower2F_TrainerSageNico::
	trainerbattle_single TRAINER_NICO, SproutTower2F_SageNicoSeenText, SproutTower2F_SageNicoBeatenText
	goto SproutTower2F_TrainerSageNico_Script



SproutTower2F_TrainerSageNico_Script::
	message SproutTower2F_SageNicoAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SproutTower2F_TrainerSageEdmond::
	trainerbattle_single TRAINER_EDMOND, SproutTower2F_SageEdmondSeenText, SproutTower2F_SageEdmondBeatenText
	goto SproutTower2F_TrainerSageEdmond_Script



SproutTower2F_TrainerSageEdmond_Script::
	message SproutTower2F_SageEdmondAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
