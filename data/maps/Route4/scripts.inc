Route4_MapScripts::
	.byte 0


Route4HPUp::
	finditem ITEM_HP_UP
	return


MtMoonSquareSign::
	msgbox MtMoonSquareSign_Text_0, MSGBOX_SIGN
	return


Route4_TrainerBirdKeeperHank::
	trainerbattle_single TRAINER_BIRD_KEEPER_HANK, Route4_BirdKeeperHankSeenText, Route4_BirdKeeperHankBeatenText
	goto Route4_TrainerBirdKeeperHank_Script

Route4_BirdKeeperHankSeenText:
	.string "I'm raising my\n"
	.string "POKéMON. Want to\l"
	.string "battle with me?$"

Route4_BirdKeeperHankBeatenText:
	.string "Ack! I lost that\n"
	.string "one…$"

Route4_TrainerBirdKeeperHank_Script::
	message Route4_BirdKeeperHankAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route4_BirdKeeperHankAfterBattleText:
	.string "If you have a\n"
	.string "specific POKéMON\p"
	.string "that you want to\n"
	.string "raise, put it out\p"
	.string "first, then switch\n"
	.string "it right away.\p"
	.string "That's how to do\n"
	.string "it.$"

Route4_TrainerPicnickerHope::
	trainerbattle_single TRAINER_PICNICKER_HOPE, Route4_PicnickerHopeSeenText, Route4_PicnickerHopeBeatenText
	goto Route4_TrainerPicnickerHope_Script

Route4_PicnickerHopeSeenText:
	.string "I have a feeling\n"
	.string "that I can win.\p"
	.string "Let's see if I'm\n"
	.string "right!$"

Route4_PicnickerHopeBeatenText:
	.string "Aww, you are too\n"
	.string "strong.$"

Route4_TrainerPicnickerHope_Script::
	message Route4_PicnickerHopeAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route4_PicnickerHopeAfterBattleText:
	.string "I heard CLEFAIRY\n"
	.string "appear at MT.MOON.\p"
	.string "But where could\n"
	.string "they be?$"

Route4_TrainerPicnickerSharon::
	trainerbattle_single TRAINER_PICNICKER_SHARON, Route4_PicnickerSharonSeenText, Route4_PicnickerSharonBeatenText
	goto Route4_TrainerPicnickerSharon_Script

Route4_PicnickerSharonSeenText:
	.string "Um…\n"
	.string "I…$"

Route4_PicnickerSharonBeatenText:
	.string "…$"

Route4_TrainerPicnickerSharon_Script::
	message Route4_PicnickerSharonAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route4_PicnickerSharonAfterBattleText:
	.string "……I'll go train\n"
	.string "some more…$"

MtMoonSquareSign_Text_0:
	.string "MT.MOON SQUARE\p"
	.string "Just go up the\n"
	.string "stairs.$"
