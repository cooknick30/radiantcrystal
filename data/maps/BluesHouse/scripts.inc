BluesHouse_MapScripts::
	.byte 0


BluesHouse_DaisyScript::
	lock
	faceplayer
	specialvar VAR_RESULT, Crystal_GetHour
	compare VAR_RESULT, 15
	goto_if_eq BluesHouse_DaisyScript_ThreePM
	message BluesHouse_DaisyHelloText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BluesHouse_DaisyScript_ThreePM::
	goto_if_set FLAG_ENGINE_DAISYS_GROOMING, BluesHouse_DaisyScript_AlreadyGroomedMon
	message BluesHouse_DaisyOfferGroomingText
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BluesHouse_DaisyScript_Refused
	message BluesHouse_DaisyWhichMonText
	waitmessage
	waitbuttonpress
	call Crystal_EventScript_DaisysGrooming
	compare VAR_RESULT, 0
	goto_if_eq BluesHouse_DaisyScript_Refused
	compare VAR_RESULT, 1
	goto_if_eq BluesHouse_DaisyScript_CantGroomEgg
	setflag FLAG_ENGINE_DAISYS_GROOMING
	message BluesHouse_DaisyAlrightText
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_WHITE
	playbgm MUS_HEAL, FALSE
	delay 120
	fadescreen FADE_FROM_WHITE
	fadedefaultbgm
	message BluesHouse_GroomedMonLooksContentText
	waitmessage
	special Crystal_PlayCurMonCry
	waitmoncry
	waitbuttonpress
	message BluesHouse_DaisyAllDoneText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


BluesHouse_DaisyScript_AlreadyGroomedMon::
	message BluesHouse_DaisyAlreadyGroomedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


BluesHouse_DaisyScript_Refused::
	message BluesHouse_DaisyRefusedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


BluesHouse_DaisyScript_CantGroomEgg::
	message BluesHouse_DaisyCantGroomEggText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
