ManiasHouse_MapScripts::
	.byte 0


ManiasHouse_ManiaScript::
	lock
	faceplayer
	goto_if_set FLAG_MANIA_TOOK_SHUCKIE_OR_LET_YOU_KEEP_HIM, ManiasHouse_ManiaScript_default_postevent
	goto_if_set FLAG_GOT_SHUCKIE, ManiasHouse_ManiaScript_alreadyhaveshuckie
	message ManiasHouse_ManiaText_AskLookAfterShuckle
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq ManiasHouse_ManiaScript_refusetotakeshuckie
	@ TODO: special GiveShuckle
	compare VAR_RESULT, FALSE
	goto_if_eq ManiasHouse_ManiaScript_partyfull
	message ManiasHouse_ManiaText_TakeCareOfShuckle
	waitmessage
	waitbuttonpress
	waitse
	message ManiasHouse_ManiaText_GotShuckle
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	closemessage
	setflag FLAG_GOT_SHUCKIE
	releaseall
	end

ManiasHouse_ManiaScript_default_postevent::
	message ManiasHouse_ManiaText_HappinessSpeech
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ManiasHouse_ManiaScript_alreadyhaveshuckie::
	goto_if_unset FLAG_ENGINE_GOT_SHUCKIE_TODAY, ManiasHouse_ManiaScript_returnshuckie
	message ManiasHouse_ManiaText_TakeCareOfShuckle
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ManiasHouse_ManiaText_AskLookAfterShuckle:
	.string "I, I'm in shock!\p"
	.string "A guy about your\n"
	.string "age with piercing\p"
	.string "eyes and long hair\n"
	.string "came in.\p"
	.string "He scared me into\n"
	.string "giving him my\l"
	.string "prized POKéMON!\p"
	.string "I still have one\n"
	.string "left, but what if\l"
	.string "he comes back?\p"
	.string "You look strong.\n"
	.string "Could you look\p"
	.string "after my POKéMON\n"
	.string "for a while?$"

ManiasHouse_ManiaScript_refusetotakeshuckie::
	message ManiasHouse_ManiaText_IfHeComesBack
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ManiasHouse_ManiaScript_partyfull::
	message ManiasHouse_ManiaText_PartyFull
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ManiasHouse_ManiaText_TakeCareOfShuckle:
	.string "Oh, thank you!\p"
	.string "Take good care of\n"
	.string "it, please!$"

ManiasHouse_ManiaText_GotShuckle:
	.string "{PLAYER} received a\n"
	.string "POKéMON.$"

ManiasHouse_ManiaText_HappinessSpeech:
	.string "For POKéMON, hap-\n"
	.string "piness is being\p"
	.string "with a person who\n"
	.string "treats them well.$"

ManiasHouse_ManiaScript_returnshuckie::
	message ManiasHouse_ManiaText_CanIHaveMyMonBack
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq ManiasHouse_ManiaScript_refused
	@ TODO: special ReturnShuckie
	compare VAR_RESULT, 0
	goto_if_eq ManiasHouse_ManiaScript_wrong
	compare VAR_RESULT, 1
	goto_if_eq ManiasHouse_ManiaScript_refused
	compare VAR_RESULT, 3
	goto_if_eq ManiasHouse_ManiaScript_superhappy
	compare VAR_RESULT, 4
	goto_if_eq ManiasHouse_ManiaScript_default_postevent
	message ManiasHouse_ManiaText_ThankYou
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_MANIA_TOOK_SHUCKIE_OR_LET_YOU_KEEP_HIM
	releaseall
	end

ManiasHouse_ManiaText_IfHeComesBack:
	.string "Oh, no… What'll\n"
	.string "I do if he comes\l"
	.string "back?$"

ManiasHouse_ManiaText_PartyFull:
	.string "Your POKéMON party\n"
	.string "is full.$"

ManiasHouse_ManiaText_CanIHaveMyMonBack:
	.string "Hi! How's my POKé-\n"
	.string "MON?\p"
	.string "I think I'm safe\n"
	.string "now, so may I have\l"
	.string "it back?$"

ManiasHouse_ManiaScript_refused::
	message ManiasHouse_ManiaText_SameAsBeingRobbed
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ManiasHouse_ManiaScript_wrong::
	message ManiasHouse_ManiaText_ShuckleNotThere
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

ManiasHouse_ManiaScript_superhappy::
	message ManiasHouse_ManiaText_ShuckleLikesYou
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_MANIA_TOOK_SHUCKIE_OR_LET_YOU_KEEP_HIM
	releaseall
	end

ManiasHouse_ManiaText_ThankYou:
	.string "Thank you!$"

ManiasHouse_ManiaText_SameAsBeingRobbed:
	.string "Oh, no, no… That's\n"
	.string "the same as being\l"
	.string "robbed.$"

ManiasHouse_ManiaText_ShuckleNotThere:
	.string "Hey, you don't\n"
	.string "have my POKéMON\l"
	.string "with you.$"

ManiasHouse_ManiaText_ShuckleLikesYou:
	.string "My POKéMON has\n"
	.string "come to like you.\p"
	.string "All right, you\n"
	.string "should keep it.\p"
	.string "But promise to\n"
	.string "be good to it!$"
