EcruteakPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EcruteakPokecenter1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

EcruteakPokecenter1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_ECRUTEAK_POKECENTER_1F, SCENE_ECRUTEAKPOKECENTER1F_MEET_BILL, EcruteakPokecenter1FMeetBillScene
	.2byte 0


EcruteakPokecenter1FCooltrainerFScript::
	msgbox EcruteakPokecenter1F_Text_EcruteakPokecenter1FCooltrainerFText, MSGBOX_NPC
	return


EcruteakPokecenter1FGymGuideScript::
	msgbox EcruteakPokecenter1F_Text_EcruteakPokecenter1FGymGuideText, MSGBOX_NPC
	return


EcruteakPokecenter1FMeetBillScene::
	lockall
	goto EcruteakPokecenter1F_EcruteakPokcenter1FBillActivatesTimeCapsuleScript

EcruteakPokecenter1F_EcruteakPokcenter1FBillActivatesTimeCapsuleScript::
	delay 60
	playse SE_EXIT
	clearflag FLAG_ECRUTEAK_POKE_CENTER_BILL
	addobject 5
	waitse
	applymovement 5, EcruteakPokecenter1FBillMovement1
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, EcruteakPokecenter1FPlayerMovement1
	waitmovement 0
	turnobject 1, DIR_NORTH
	delay 20
	turnobject 1, DIR_SOUTH
	delay 60
	turnobject 1, DIR_NORTH
	delay 20
	turnobject 1, DIR_SOUTH
	delay 40
	turnobject 5, DIR_SOUTH
	delay 20
	message EcruteakPokecenter1F_BillText1
	waitmessage
	waitbuttonpress
	goto EcruteakPokecenter1F_EcruteakPokcenter1FBillActivatesTimeCapsuleScript_PointlessJump

EcruteakPokecenter1FBillMovement1:
	walk_right
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_up
	step_end

EcruteakPokecenter1FPlayerMovement1:
	walk_up
	walk_up
	walk_up
	step_end


EcruteakPokecenter1F_EcruteakPokcenter1FBillActivatesTimeCapsuleScript_PointlessJump::
	message EcruteakPokecenter1F_BillText2
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 5, EcruteakPokecenter1FBillMovement2
	waitmovement 0
	playse SE_EXIT
	removeobject 5
	clearflag FLAG_MET_BILL
	setflag FLAG_ENGINE_TIME_CAPSULE
	setvar VAR_SCENE_ECRUTEAK_POKECENTER_1F, SCENE_ECRUTEAKPOKECENTER1F_NOOP
	waitse
	releaseall
	end


EcruteakPokecenter1FBillMovement2:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

EcruteakPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

EcruteakPokecenter1FPokefanMScript::
	lock
	@ TODO(link): special CheckMobileAdapterStatusSpecial
	compare VAR_RESULT, FALSE
	goto_if_ne EcruteakPokecenter1FPokefanMScript_mobile
	faceplayer
	message EcruteakPokecenter1FPokefanMText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakPokecenter1FPokefanMScript_mobile::
	faceplayer
	message EcruteakPokecenter1FPokefanMTextMobile
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



EcruteakPokecenter1F_ObjectEvent::
	lock
	faceplayer
	message EcruteakPokecenter1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
