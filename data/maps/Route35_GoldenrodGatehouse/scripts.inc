Route35_GoldenrodGatehouse_MapScripts::
	.byte 0


Route35GoldenrodGateFisherScript::
	msgbox Route35GoldenrodGate_Text_Route35GoldenrodGateFisherText, MSGBOX_NPC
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
	setvar VAR_0x8004, SPECIES_SPEAROW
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


Route35GoldenrodGate_RandyScript_refused::
	message Route35GoldenrodGateRandyOhNeverMindThenText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route35GoldenrodGate_RandyScript_partyfull::
	message Route35GoldenrodGateRandyCantCarryAnotherMonText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



Route35GoldenrodGate_RandyScript_bagfull::
	closemessage
	releaseall
	end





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
