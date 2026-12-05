SproutTower_2F_MapScripts::
	.byte 0


SproutTower2FXAccuracy::
	finditem ITEM_X_ACCURACY
	return


SproutTower2FStatue::
	msgbox SproutTower2FStatue_Text_0, MSGBOX_SIGN
	return


SproutTower2F_TrainerSageNico::
	trainerbattle_single TRAINER_NICO, SproutTower2F_SageNicoSeenText, SproutTower2F_SageNicoBeatenText
	goto SproutTower2F_TrainerSageNico_Script

SproutTower2F_SageNicoSeenText:
	.string "However hard we\n"
	.string "battle, the TOWER\l"
	.string "will stand strong.$"

SproutTower2F_SageNicoBeatenText:
	.string "I fought hard but\n"
	.string "I'm too weak.$"

SproutTower2F_TrainerSageNico_Script::
	message SproutTower2F_SageNicoAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SproutTower2F_SageNicoAfterBattleText:
	.string "The flexible pil-\n"
	.string "lar protects the\p"
	.string "TOWER, even from\n"
	.string "earthquakes.$"

SproutTower2F_TrainerSageEdmond::
	trainerbattle_single TRAINER_EDMOND, SproutTower2F_SageEdmondSeenText, SproutTower2F_SageEdmondBeatenText
	goto SproutTower2F_TrainerSageEdmond_Script

SproutTower2F_SageEdmondSeenText:
	.string "…Sway like leaves\n"
	.string "in the wind…$"

SproutTower2F_SageEdmondBeatenText:
	.string "Oh, I'm weak!$"

SproutTower2F_TrainerSageEdmond_Script::
	message SproutTower2F_SageEdmondAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SproutTower2F_SageEdmondAfterBattleText:
	.string "I tried to copy\n"
	.string "BELLSPROUT's\p"
	.string "gentle movements\n"
	.string "for battle…\p"
	.string "But I didn't train\n"
	.string "well enough.$"

SproutTower2FStatue_Text_0:
	.string "A POKéMON statue…\p"
	.string "It looks very\n"
	.string "distinguished.$"
