CeladonPokecenter1F_MapScripts::
	.byte 0


CeladonPokecenter1FPharmacistScript::
	msgbox CeladonPokecenter1F_Text_CeladonPokecenter1FPharmacistText, MSGBOX_NPC
	return


CeladonPokecenter1FCooltrainerFScript::
	msgbox CeladonPokecenter1F_Text_CeladonPokecenter1FCooltrainerFText, MSGBOX_NPC
	return


CeladonPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

CeladonPokecenter1FGentlemanScript::
	lock
	goto Crystal_Std_HappinessCheckScript

CeladonPokecenter1F_CeladonEusine::
	lock
	faceplayer
	message CeladonPokecenter1F_CeladonEusineText1
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, 245
	specialvar VAR_RESULT, Crystal_MonCheck
	compare VAR_RESULT, FALSE
	goto_if_eq CeladonPokecenter1F_CeladonEusine_NoSuicune
	specialvar VAR_RESULT, Crystal_BeastsCheck
	compare VAR_RESULT, FALSE
	goto_if_ne CeladonPokecenter1F_CeladonEusine_HoOh
	message CeladonPokecenter1F_NoBeastsText
	waitmessage
	waitbuttonpress
	goto CeladonPokecenter1F_CeladonEusine_NoSuicune


CeladonPokecenter1F_CeladonEusine_NoSuicune::
	closemessage
	releaseall
	end

CeladonPokecenter1F_CeladonEusine_HoOh::
	message CeladonPokecenter1F_EusineLeavesCeladonText
	waitmessage
	waitbuttonpress
	closemessage
	specialvar VAR_RESULT, Crystal_GetPlayerFacing
	compare VAR_RESULT, 1
	goto_if_eq CeladonPokecenter1F_CeladonEusine_Location1
	applymovement 5, CeladonPokecenter1F_CeladonEusine_Movement1
	waitmovement 0
	goto CeladonPokecenter1F_CeladonEusine_Continue



CeladonPokecenter1F_CeladonEusine_Location1::
	applymovement 5, CeladonPokecenter1F_CeladonEusine_Movement2
	waitmovement 0
	goto CeladonPokecenter1F_CeladonEusine_Continue

CeladonPokecenter1F_CeladonEusine_Movement1:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

CeladonPokecenter1F_CeladonEusine_Continue::
	removeobject 5
	playse SE_EXIT
	waitse
	releaseall
	end

CeladonPokecenter1F_CeladonEusine_Movement2:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end
