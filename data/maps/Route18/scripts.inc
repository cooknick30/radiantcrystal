Route18_MapScripts::
	.byte 0


Route18Sign::
	msgbox Route18_Text_Route18SignText, MSGBOX_SIGN
	return


Route18_TrainerBirdKeeperBoris::
	trainerbattle_single TRAINER_BIRD_KEEPER_BORIS, Route18_BirdKeeperBorisSeenText, Route18_BirdKeeperBorisBeatenText
	goto Route18_TrainerBirdKeeperBoris_Script



Route18_TrainerBirdKeeperBoris_Script::
	message Route18_BirdKeeperBorisAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route18_TrainerBirdKeeperBob::
	trainerbattle_single TRAINER_BIRD_KEEPER_BOB, Route18_BirdKeeperBobSeenText, Route18_BirdKeeperBobBeatenText
	goto Route18_TrainerBirdKeeperBob_Script



Route18_TrainerBirdKeeperBob_Script::
	message Route18_BirdKeeperBobAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
