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
	specialvar VAR_RESULT, Crystal_GiveShuckle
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




ManiasHouse_ManiaScript_returnshuckie::
	message ManiasHouse_ManiaText_CanIHaveMyMonBack
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq ManiasHouse_ManiaScript_refused
	call Crystal_EventScript_ReturnShuckie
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
