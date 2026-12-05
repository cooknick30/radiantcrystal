Route35_GoldenrodGatehouse_MapScripts::
	.byte 0


Route35GoldenrodGateFisherScript::
	msgbox Route35GoldenrodGateFisherScript_Text_0, MSGBOX_NPC
	return


Route35GoldenrodGate_RandyScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HP_UP_FROM_RANDY, Route35GoldenrodGate_RandyScript_gothpup
	goto_if_set FLAG_GAVE_KENYA, Route35GoldenrodGate_RandyScript_questcomplete
	goto_if_set FLAG_GOT_KENYA, Route35GoldenrodGate_RandyScript_alreadyhavekenya
	message Route35GoldenrodGateRandyAskTakeThisMonToMyFriendText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route35GoldenrodGate_RandyScript_refused
	message Route35GoldenrodGateRandyThanksText
	waitmessage
	waitbuttonpress
	waitse
	getpartysize
	compare VAR_RESULT, 6
	goto_if_eq Route35GoldenrodGate_RandyScript_partyfull
	message Route35GoldenrodGatePlayerReceivedAMonWithMailText
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	givemon SPECIES_SPEAROW, 10, ITEM_NONE
	call Crystal_EventScript_GivePokeResult
	@ TODO: givepokemail GiftSpearowMail
	setflag FLAG_GOT_KENYA
	goto Route35GoldenrodGate_RandyScript_alreadyhavekenya

Route35GoldenrodGate_RandyScript_gothpup::
	message Route35GoldenrodGateRandyMyPalWasSnoozingRightText
	waitmessage
	waitbuttonpress
	goto Route35GoldenrodGate_RandyScript_bagfull

Route35GoldenrodGate_RandyScript_questcomplete::
	message Route35GoldenrodGateRandySomethingForYourTroubleText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HP_UP, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route35GoldenrodGate_RandyScript_bagfull
	setflag FLAG_GOT_HP_UP_FROM_RANDY
	goto Route35GoldenrodGate_RandyScript_gothpup

Route35GoldenrodGate_RandyScript_alreadyhavekenya::
	message Route35GoldenrodGateRandyWeirdTreeBlockingRoadText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35GoldenrodGateRandyAskTakeThisMonToMyFriendText:
	.string "Excuse me, kid!\n"
	.string "Can you do a guy\l"
	.string "a favor?\p"
	.string "Can you take this\n"
	.string "POKéMON with MAIL\l"
	.string "to my friend?\p"
	.string "He's on ROUTE 31.$"

Route35GoldenrodGate_RandyScript_refused::
	message Route35GoldenrodGateRandyOhNeverMindThenText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35GoldenrodGateRandyThanksText:
	.string "You will? Perfect!\n"
	.string "Thanks, kid!\p"
	.string "My pal's a chubby\n"
	.string "guy who snoozes\l"
	.string "all the time.\p"
	.string "You'll recognize\n"
	.string "him right away!$"

Route35GoldenrodGate_RandyScript_partyfull::
	message Route35GoldenrodGateRandyCantCarryAnotherMonText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35GoldenrodGatePlayerReceivedAMonWithMailText:
	.string "{PLAYER} received a\n"
	.string "POKéMON with MAIL.$"

Route35GoldenrodGateRandyMyPalWasSnoozingRightText:
	.string "My pal was snooz-\n"
	.string "ing, right? Heh,\l"
	.string "what'd I say?$"

Route35GoldenrodGate_RandyScript_bagfull::
	closemessage
	releaseall
	end

Route35GoldenrodGateRandySomethingForYourTroubleText:
	.string "Thanks, kid! You\n"
	.string "made the delivery\l"
	.string "for me!\p"
	.string "Here's something\n"
	.string "for your trouble!$"

Route35GoldenrodGateRandyWeirdTreeBlockingRoadText:
	.string "You can read it,\n"
	.string "but don't lose it!\l"
	.string "ROUTE 31!\p"
	.string "Oh, yeah. There\n"
	.string "was a weird tree\l"
	.string "blocking the road.\p"
	.string "I wonder if it's\n"
	.string "been cleared?$"

Route35GoldenrodGateRandyOhNeverMindThenText:
	.string "Oh… Never mind,\n"
	.string "then…$"

Route35GoldenrodGateRandyCantCarryAnotherMonText:
	.string "You can't carry\n"
	.string "another POKéMON…$"

Route35GoldenrodGatePokefanFScript::
	lock
	faceplayer
	goto_if_set FLAG_FOUGHT_SUDOWOODO, Route35GoldenrodGatePokefanFScript_FoughtSudowoodo
	message Route35GoldenrodGatePokefanFText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35GoldenrodGatePokefanFScript_FoughtSudowoodo::
	message Route35GoldenrodGatePokefanFText_FoughtSudowoodo
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route35GoldenrodGatePokefanFText:
	.string "A strange tree is\n"
	.string "blocking the road.\p"
	.string "It wriggles around\n"
	.string "if you talk to it.\p"
	.string "I heard it became\n"
	.string "wild when someone\p"
	.string "watered it with a\n"
	.string "SQUIRTBOTTLE.$"

Route35GoldenrodGatePokefanFText_FoughtSudowoodo:
	.string "I like the POKéMON\n"
	.string "Lullaby they play\l"
	.string "on the radio.$"

Route35GoldenrodGateFisherScript_Text_0:
	.string "I wonder how many\n"
	.string "kinds of POKéMON\p"
	.string "there are in the\n"
	.string "world.\p"
	.string "Three years ago,\n"
	.string "PROF.OAK said that\p"
	.string "there were 150\n"
	.string "different kinds.$"
