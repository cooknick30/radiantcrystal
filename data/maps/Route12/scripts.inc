Route12_MapScripts::
	.byte 0


Route12Calcium::
	finditem ITEM_CALCIUM
	return


Route12Nugget::
	finditem ITEM_NUGGET
	return


Route12Sign::
	msgbox Route12Sign_Text_0, MSGBOX_SIGN
	return


FishingSpotSign::
	msgbox FishingSpotSign_Text_0, MSGBOX_SIGN
	return


Route12_TrainerFisherMartin::
	trainerbattle_single TRAINER_FISHER_MARTIN, Route12_FisherMartinSeenText, Route12_FisherMartinBeatenText
	goto Route12_TrainerFisherMartin_Script

Route12_FisherMartinSeenText:
	.string "Patience is the\n"
	.string "key to both fish-\l"
	.string "ing and POKéMON.$"

Route12_FisherMartinBeatenText:
	.string "Gwaaah!$"

Route12_TrainerFisherMartin_Script::
	message Route12_FisherMartinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route12_FisherMartinAfterBattleText:
	.string "I'm too impatient\n"
	.string "for fishing…$"

Route12_TrainerFisherStephen::
	trainerbattle_single TRAINER_FISHER_STEPHEN, Route12_FisherStephenSeenText, Route12_FisherStephenBeatenText
	goto Route12_TrainerFisherStephen_Script

Route12_FisherStephenSeenText:
	.string "I feel so content,\n"
	.string "fishing while lis-\l"
	.string "tening to some\l"
	.string "tunes on my radio.$"

Route12_FisherStephenBeatenText:
	.string "My stupid radio\n"
	.string "distracted me!$"

Route12_TrainerFisherStephen_Script::
	message Route12_FisherStephenAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route12_FisherStephenAfterBattleText:
	.string "Have you checked\n"
	.string "out KANTO's radio\p"
	.string "programs? We get a\n"
	.string "good variety here.$"

Route12_TrainerFisherBarney::
	trainerbattle_single TRAINER_FISHER_BARNEY, Route12_FisherBarneySeenText, Route12_FisherBarneyBeatenText
	goto Route12_TrainerFisherBarney_Script

Route12_FisherBarneySeenText:
	.string "What's most impor-\n"
	.string "tant in our every-\l"
	.string "day lives?$"

Route12_FisherBarneyBeatenText:
	.string "The answer is\n"
	.string "coming up next!$"

Route12_TrainerFisherBarney_Script::
	message Route12_FisherBarneyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route12_FisherBarneyAfterBattleText:
	.string "I think electric-\n"
	.string "ity is the most\p"
	.string "important thing in\n"
	.string "our daily lives.\p"
	.string "If it weren't,\n"
	.string "people wouldn't\p"
	.string "have made such a\n"
	.string "fuss when the\p"
	.string "POWER PLANT went\n"
	.string "out of commission.$"

Route12_TrainerFisherKyle::
	trainerbattle_single TRAINER_FISHER_KYLE, Route12_FisherKyleSeenText, Route12_FisherKyleBeatenText
	goto Route12_TrainerFisherKyle_Script

Route12_FisherKyleSeenText:
	.string "Do you remember?$"

Route12_FisherKyleBeatenText:
	.string "You do remember?$"

Route12_TrainerFisherKyle_Script::
	message Route12_FisherKyleAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route12_FisherKyleAfterBattleText:
	.string "The tug you feel\n"
	.string "on the ROD when\p"
	.string "you hook a POKé-\n"
	.string "MON…\p"
	.string "That's the best\n"
	.string "feeling ever for\l"
	.string "an angler like me.$"

Route12Sign_Text_0:
	.string "ROUTE 12\p"
	.string "NORTH TO LAVENDER\n"
	.string "TOWN$"

FishingSpotSign_Text_0:
	.string "FISHING SPOT$"
