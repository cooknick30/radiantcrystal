GoldenrodCity_House1_MapScripts::
	.byte 0


GoldenrodHappinessRaterPokefanMScript::
	msgbox GoldenrodHappinessRaterPokefanMScript_Text_0, MSGBOX_NPC
	return


GoldenrodHappinessRaterTwinScript::
	msgbox GoldenrodHappinessRaterTwinScript_Text_0, MSGBOX_NPC
	return


GoldenrodHappinessRaterTeacherScript::
	lock
	faceplayer
	@ TODO: special GetFirstPokemonHappiness
	message GoldenrodHappinessRaterTeacherText
	waitmessage
	waitbuttonpress
	compare VAR_RESULT, 249
	goto_if_gt GoldenrodHappinessRaterTeacherScript_LovesYouALot
	compare VAR_RESULT, 199
	goto_if_gt GoldenrodHappinessRaterTeacherScript_ReallyTrustsYou
	compare VAR_RESULT, 149
	goto_if_gt GoldenrodHappinessRaterTeacherScript_SortOfHappy
	compare VAR_RESULT, 99
	goto_if_gt GoldenrodHappinessRaterTeacherScript_QuiteCute
	compare VAR_RESULT, 49
	goto_if_gt GoldenrodHappinessRaterTeacherScript_NotUsedToYou
	goto GoldenrodHappinessRaterTeacherScript_LooksMean

GoldenrodHappinessRaterTeacherText:
	.string "If you treat your\n"
	.string "POKéMON nicely,\p"
	.string "they will love you\n"
	.string "in return.\p"
	.string "Oh? Let me see\n"
	.string "your {STR_VAR_1}…$"

GoldenrodHappinessRaterTeacherScript_LovesYouALot::
	message GoldenrodHappinessRater_GoldenrodHappinessRatingText_LovesYouALot
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodHappinessRaterTeacherScript_ReallyTrustsYou::
	message GoldenrodHappinessRater_GoldenrodHappinessRatingText_ReallyTrustsYou
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodHappinessRaterTeacherScript_SortOfHappy::
	message GoldenrodHappinessRater_GoldenrodHappinessRatingText_SortOfHappy
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodHappinessRaterTeacherScript_QuiteCute::
	message GoldenrodHappinessRater_GoldenrodHappinessRatingText_QuiteCute
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodHappinessRaterTeacherScript_NotUsedToYou::
	message GoldenrodHappinessRater_GoldenrodHappinessRatingText_NotUsedToYou
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodHappinessRaterTeacherScript_LooksMean::
	message GoldenrodHappinessRater_GoldenrodHappinessRatingText_LooksMean
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodHappinessRater_GoldenrodHappinessRatingText_LovesYouALot:
	.string "It looks really\n"
	.string "happy! It must\l"
	.string "love you a lot.$"

GoldenrodHappinessRater_GoldenrodHappinessRatingText_ReallyTrustsYou:
	.string "I get the feeling\n"
	.string "that it really\l"
	.string "trusts you.$"

GoldenrodHappinessRater_GoldenrodHappinessRatingText_SortOfHappy:
	.string "It's friendly to-\n"
	.string "ward you. It looks\l"
	.string "sort of happy.$"

GoldenrodHappinessRater_GoldenrodHappinessRatingText_QuiteCute:
	.string "It's quite cute.$"

GoldenrodHappinessRater_GoldenrodHappinessRatingText_NotUsedToYou:
	.string "You should treat\n"
	.string "it better. It's\l"
	.string "not used to you.$"

GoldenrodHappinessRater_GoldenrodHappinessRatingText_LooksMean:
	.string "It doesn't seem to\n"
	.string "like you at all.\l"
	.string "It looks mean.$"

GoldenrodHappinessRater_HappinessRatersHouseBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript

GoldenrodHappinessRater_HappinessRatersHouseRadio::
	lockall
	goto Crystal_Std_Radio2Script

GoldenrodHappinessRaterPokefanMScript_Text_0:
	.string "I keep losing in\n"
	.string "battles, and my\p"
	.string "POKéMON end up\n"
	.string "fainting…\p"
	.string "Maybe that's why\n"
	.string "my POKéMON don't\l"
	.string "like me much…$"

GoldenrodHappinessRaterTwinScript_Text_0:
	.string "When I use an item\n"
	.string "on my POKéMON, it\l"
	.string "acts really glad!$"
