Route18_MapScripts::
	.byte 0


Route18Sign::
	msgbox Route18Sign_Text_0, MSGBOX_SIGN
	return


Route18_TrainerBirdKeeperBoris::
	trainerbattle_single TRAINER_BIRD_KEEPER_BORIS, Route18_BirdKeeperBorisSeenText, Route18_BirdKeeperBorisBeatenText
	goto Route18_TrainerBirdKeeperBoris_Script

Route18_BirdKeeperBorisSeenText:
	.string "If you're looking\n"
	.string "for POKéMON, you\p"
	.string "have to look in\n"
	.string "the tall grass.$"

Route18_BirdKeeperBorisBeatenText:
	.string "Ayieee!$"

Route18_TrainerBirdKeeperBoris_Script::
	message Route18_BirdKeeperBorisAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route18_BirdKeeperBorisAfterBattleText:
	.string "Since you're so\n"
	.string "strong, it must be\l"
	.string "fun to battle.$"

Route18_TrainerBirdKeeperBob::
	trainerbattle_single TRAINER_BIRD_KEEPER_BOB, Route18_BirdKeeperBobSeenText, Route18_BirdKeeperBobBeatenText
	goto Route18_TrainerBirdKeeperBob_Script

Route18_BirdKeeperBobSeenText:
	.string "CYCLING ROAD is a\n"
	.string "quick shortcut to\l"
	.string "CELADON.$"

Route18_BirdKeeperBobBeatenText:
	.string "…Whew!$"

Route18_TrainerBirdKeeperBob_Script::
	message Route18_BirdKeeperBobAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route18_BirdKeeperBobAfterBattleText:
	.string "If you don't have\n"
	.string "a BICYCLE, you're\p"
	.string "not allowed to use\n"
	.string "the shortcut.$"

Route18Sign_Text_0:
	.string "ROUTE 18\p"
	.string "CELADON CITY -\n"
	.string "FUCHSIA CITY$"
