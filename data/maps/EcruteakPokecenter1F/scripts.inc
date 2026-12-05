EcruteakPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EcruteakPokecenter1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

EcruteakPokecenter1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_ECRUTEAK_POKECENTER_1F, SCENE_ECRUTEAKPOKECENTER1F_MEET_BILL, EcruteakPokecenter1FMeetBillScene
	.2byte 0


EcruteakPokecenter1FCooltrainerFScript::
	msgbox EcruteakPokecenter1FCooltrainerFScript_Text_0, MSGBOX_NPC
	return


EcruteakPokecenter1FGymGuideScript::
	msgbox EcruteakPokecenter1FGymGuideScript_Text_0, MSGBOX_NPC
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
	walk_up
	walk_up
	walk_up
	walk_up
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

EcruteakPokecenter1F_BillText1:
	.string "Hi, I'm BILL. And\n"
	.string "who are you?\p"
	.string "Hmm, {PLAYER}, huh?\n"
	.string "You've come at the\l"
	.string "right time.$"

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

EcruteakPokecenter1F_BillText2:
	.string "I just finished\n"
	.string "adjustments on my\l"
	.string "TIME CAPSULE.\p"
	.string "You know that\n"
	.string "POKéMON can be\l"
	.string "traded, right?\p"
	.string "My TIME CAPSULE\n"
	.string "was developed to\p"
	.string "enable trades with\n"
	.string "the past.\p"
	.string "But you can't send\n"
	.string "anything that\p"
	.string "didn't exist in\n"
	.string "the past.\p"
	.string "If you did, the PC\n"
	.string "in the past would\l"
	.string "have a breakdown.\p"
	.string "So you have to\n"
	.string "remove anything\p"
	.string "that wasn't around\n"
	.string "in the past.\p"
	.string "Put simply, no\n"
	.string "sending new moves\p"
	.string "or new POKéMON in\n"
	.string "the TIME CAPSULE.\p"
	.string "Don't you worry.\n"
	.string "I'm done with the\l"
	.string "adjustments.\p"
	.string "Tomorrow, TIME\n"
	.string "CAPSULES will be\p"
	.string "running at all\n"
	.string "POKéMON CENTERS.\p"
	.string "I have to hurry on\n"
	.string "back to GOLDENROD\l"
	.string "and see my folks.\p"
	.string "Buh-bye!$"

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

EcruteakPokecenter1FPokefanMText:
	.string "The way the KIMONO\n"
	.string "GIRLS dance is\p"
	.string "marvelous. Just\n"
	.string "like the way they\l"
	.string "use their POKéMON.$"

EcruteakPokecenter1FPokefanMTextMobile:
	.string "You must be hoping\n"
	.string "to battle more\p"
	.string "people, right?\n"
	.string "There's apparently\p"
	.string "some place where\n"
	.string "trainers gather.\p"
	.string "Where, you ask?\p"
	.string "It's a little past\n"
	.string "OLIVINE CITY.$"

EcruteakPokecenter1F_ObjectEvent::
	lock
	faceplayer
	message EcruteakPokecenter1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakPokecenter1F_ObjectEventText:
	.string "Object event$"

EcruteakPokecenter1FCooltrainerFScript_Text_0:
	.string "MORTY, the GYM\n"
	.string "LEADER, is soooo\l"
	.string "cool.\p"
	.string "His POKéMON are\n"
	.string "really tough too.$"

EcruteakPokecenter1FGymGuideScript_Text_0:
	.string "LAKE OF RAGE…\p"
	.string "The appearance of\n"
	.string "a GYARADOS swarm…\p"
	.string "I smell a conspir-\n"
	.string "acy. I know it!$"
