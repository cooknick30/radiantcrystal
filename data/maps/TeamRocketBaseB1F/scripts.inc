TeamRocketBaseB1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TeamRocketBaseB1FHideSecurityGruntCallback_Callback
	.byte 0


TeamRocketBaseB1FHyperPotion::
	finditem ITEM_HYPER_POTION
	return


TeamRocketBaseB1FNugget::
	finditem ITEM_NUGGET
	return


TeamRocketBaseB1FGuardSpec::
	finditem ITEM_GUARD_SPEC
	return


TeamRocketBaseB1FSecurityCamera::
	msgbox TeamRocketBaseB1FSecurityCamera_Text_0, MSGBOX_SIGN
	return


TeamRocketBaseB1FHideSecurityGruntCallback_Callback::
	setflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	end

TeamRocketBaseB1F_ObjectEvent::
	lock
	faceplayer
	message TeamRocketBaseB1F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB1F_ObjectEventText:
	.string "Object event$"

TeamRocketBaseB1F_TrainerGruntM16::
	trainerbattle_single TRAINER_GRUNT_M_16, TeamRocketBaseB1F_GruntM16SeenText, TeamRocketBaseB1F_GruntM16BeatenText
	goto TeamRocketBaseB1F_TrainerGruntM16_Script

TeamRocketBaseB1F_GruntM16SeenText:
	.string "Heheh. Feeling\n"
	.string "lucky, punk?\p"
	.string "Go ahead, take\n"
	.string "another step.\p"
	.string "We've got traps\n"
	.string "set in the floor!$"

TeamRocketBaseB1F_GruntM16BeatenText:
	.string "Kaboom!$"

TeamRocketBaseB1F_TrainerGruntM16_Script::
	message TeamRocketBaseB1F_GruntM16AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB1F_GruntM16AfterBattleText:
	.string "I don't even know\n"
	.string "where the traps\l"
	.string "are planted.\p"
	.string "You'll just have\n"
	.string "to collect your\l"
	.string "courage and walk.$"

TeamRocketBaseB1F_TrainerScientistJed::
	trainerbattle_single TRAINER_SCIENTIST_JED, TeamRocketBaseB1F_ScientistJedSeenText, TeamRocketBaseB1F_ScientistJedBeatenText
	goto TeamRocketBaseB1F_TrainerScientistJed_Script

TeamRocketBaseB1F_ScientistJedSeenText:
	.string "This was once a\n"
	.string "ninja hideout.\p"
	.string "There are traps to\n"
	.string "confound intruders\l"
	.string "like you.$"

TeamRocketBaseB1F_ScientistJedBeatenText:
	.string "I get it…$"

TeamRocketBaseB1F_TrainerScientistJed_Script::
	message TeamRocketBaseB1F_ScientistJedAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB1F_ScientistJedAfterBattleText:
	.string "All right. I'll\n"
	.string "divulge a secret\l"
	.string "about our hideout.\p"
	.string "That thing on the\n"
	.string "floor up ahead is\l"
	.string "a warp panel.\p"
	.string "If you step on it,\n"
	.string "you'll be warped\p"
	.string "back to the en-\n"
	.string "trance.$"

TeamRocketBaseB1F_SecurityCamera1a::
	lockall
	goto_if_set FLAG_SECURITY_CAMERA_1, TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	goto_if_set FLAG_TEAM_ROCKET_BASE_POPULATION, TeamRocketBaseB1F_NoSecurityCamera
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	setobjectxyperm 1, 19, 2
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement1
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt1_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	setobjectxyperm 1, 19, 2
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement1
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt2_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	setflag FLAG_SECURITY_CAMERA_1
	releaseall
	end

TeamRocketBaseB1F_NoSecurityCamera::
	releaseall
	end

TeamRocketBaseB1F_PlaySecurityCameraSounds_Call::
	playse SE_SELECT
	delay 20
	playse SE_SELECT
	delay 20
	playse SE_SELECT
	delay 20
	playse SE_SELECT
	delay 20
	playse SE_SELECT
	delay 20
	playse SE_SELECT
	return

TeamRocketBaseB1F_SecurityCameraMovement1:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

TeamRocketBaseB1F_TrainerCameraGrunt1_Call::
	message TeamRocketBaseB1F_CameraGrunt1SeenText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_LAST_TALKED, 1
	trainerbattle_no_intro TRAINER_GRUNT_M_20, TeamRocketBaseB1F_CameraGrunt1BeatenText
	removeobject 1
	return

TeamRocketBaseB1F_TrainerCameraGrunt2_Call::
	message TeamRocketBaseB1F_CameraGrunt2SeenText
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_LAST_TALKED, 1
	trainerbattle_no_intro TRAINER_GRUNT_M_21, TeamRocketBaseB1F_CameraGrunt2BeatenText
	removeobject 1
	return

TeamRocketBaseB1F_CameraGrunt1SeenText:
	.string "Hey!\n"
	.string "Intruder alert!$"

TeamRocketBaseB1F_CameraGrunt1BeatenText:
	.string "Dang… I failed…$"

TeamRocketBaseB1F_CameraGrunt2SeenText:
	.string "It's my turn!\n"
	.string "There's no escape!$"

TeamRocketBaseB1F_CameraGrunt2BeatenText:
	.string "Surveillance cams\n"
	.string "are in the POKéMON\l"
	.string "statues.\p"
	.string "We'll keep appear-\n"
	.string "ing until you trip\l"
	.string "a secret switch.$"

TeamRocketBaseB1F_SecurityCamera1b::
	lockall
	goto_if_set FLAG_SECURITY_CAMERA_1, TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	goto_if_set FLAG_TEAM_ROCKET_BASE_POPULATION, TeamRocketBaseB1F_NoSecurityCamera
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	setobjectxyperm 1, 19, 3
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement1
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt1_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	setobjectxyperm 1, 19, 3
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement1
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt2_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	setflag FLAG_SECURITY_CAMERA_1
	releaseall
	end

TeamRocketBaseB1F_SecurityCamera2a::
	lockall
	goto_if_set FLAG_SECURITY_CAMERA_2, TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	goto_if_set FLAG_TEAM_ROCKET_BASE_POPULATION, TeamRocketBaseB1F_NoSecurityCamera
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	setobjectxyperm 1, 4, 7
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement2
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt1_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	setobjectxyperm 1, 12, 5
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement3
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt2_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	setflag FLAG_SECURITY_CAMERA_2
	releaseall
	end

TeamRocketBaseB1F_SecurityCameraMovement2:
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_right
	step_end

TeamRocketBaseB1F_SecurityCameraMovement3:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end

TeamRocketBaseB1F_SecurityCamera2b::
	lockall
	goto_if_set FLAG_SECURITY_CAMERA_2, TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	goto_if_set FLAG_TEAM_ROCKET_BASE_POPULATION, TeamRocketBaseB1F_NoSecurityCamera
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	setobjectxyperm 1, 4, 8
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement4
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt1_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	setobjectxyperm 1, 12, 5
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement5
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt2_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	setflag FLAG_SECURITY_CAMERA_2
	releaseall
	end

TeamRocketBaseB1F_SecurityCameraMovement4:
	jump_2_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_right
	step_end

TeamRocketBaseB1F_SecurityCameraMovement5:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end

TeamRocketBaseB1F_SecurityCamera3a::
	lockall
	goto_if_set FLAG_SECURITY_CAMERA_3, TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	goto_if_set FLAG_TEAM_ROCKET_BASE_POPULATION, TeamRocketBaseB1F_NoSecurityCamera
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	setobjectxyperm 1, 19, 6
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement1
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt1_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	setobjectxyperm 1, 25, 11
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement6
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt2_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	setflag FLAG_SECURITY_CAMERA_3
	releaseall
	end

TeamRocketBaseB1F_SecurityCameraMovement6:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	step_end

TeamRocketBaseB1F_SecurityCamera3b::
	lockall
	goto_if_set FLAG_SECURITY_CAMERA_3, TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	goto_if_set FLAG_TEAM_ROCKET_BASE_POPULATION, TeamRocketBaseB1F_NoSecurityCamera
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	setobjectxyperm 1, 19, 7
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement1
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt1_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	setobjectxyperm 1, 25, 12
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement7
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt2_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	setflag FLAG_SECURITY_CAMERA_3
	releaseall
	end

TeamRocketBaseB1F_SecurityCameraMovement7:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_left
	step_end

TeamRocketBaseB1F_SecurityCamera4::
	lockall
	goto_if_set FLAG_SECURITY_CAMERA_4, TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	goto_if_set FLAG_TEAM_ROCKET_BASE_POPULATION, TeamRocketBaseB1F_NoSecurityCamera
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	setobjectxyperm 1, 17, 16
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement1
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt1_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	setobjectxyperm 1, 25, 11
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement8
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt2_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	setflag FLAG_SECURITY_CAMERA_4
	releaseall
	end

TeamRocketBaseB1F_SecurityCameraMovement8:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

TeamRocketBaseB1F_SecurityCamera5::
	lockall
	goto_if_set FLAG_SECURITY_CAMERA_5, TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	goto_if_set FLAG_TEAM_ROCKET_BASE_POPULATION, TeamRocketBaseB1F_NoSecurityCamera
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	setobjectxyperm 1, 3, 16
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	turnobject OBJ_EVENT_ID_PLAYER, DIR_WEST
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement1
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt1_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	call TeamRocketBaseB1F_PlaySecurityCameraSounds_Call
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	setobjectxyperm 1, 14, 16
	clearflag FLAG_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_SecurityCameraMovement9
	waitmovement 0
	call TeamRocketBaseB1F_TrainerCameraGrunt2_Call
	compare VAR_RESULT, 1
	goto_if_eq TeamRocketBaseB1F_NoSecurityCamera
	setflag FLAG_SECURITY_CAMERA_5
	releaseall
	end

TeamRocketBaseB1F_SecurityCameraMovement9:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

TeamRocketBaseB1F_ExplodingTrap1::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_1, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_KoffingExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_1
	releaseall
	end

TeamRocketBaseB1F_NoExplodingTrap::
	releaseall
	end

TeamRocketBaseB1F_KoffingExplodingTrap_Call::
	fadescreen FADE_TO_WHITE
	playmoncry SPECIES_KOFFING, 0
	fadescreen FADE_FROM_WHITE
	@ TODO: setlasttalked -1
	@ loadvar VAR_BATTLETYPE, BATTLETYPE_TRAP: Emerald scripted wild battles cannot be run from
	setwildbattle SPECIES_KOFFING, 21, ITEM_NONE
	dowildbattle
	return

TeamRocketBaseB1F_ExplodingTrap2::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_2, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_VoltorbExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_2
	releaseall
	end

TeamRocketBaseB1F_VoltorbExplodingTrap_Call::
	fadescreen FADE_TO_WHITE
	playmoncry SPECIES_VOLTORB, 0
	fadescreen FADE_FROM_WHITE
	@ TODO: setlasttalked -1
	@ loadvar VAR_BATTLETYPE, BATTLETYPE_TRAP: Emerald scripted wild battles cannot be run from
	setwildbattle SPECIES_VOLTORB, 23, ITEM_NONE
	dowildbattle
	return

TeamRocketBaseB1F_ExplodingTrap3::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_3, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_GeodudeExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_3
	releaseall
	end

TeamRocketBaseB1F_GeodudeExplodingTrap_Call::
	fadescreen FADE_TO_WHITE
	playmoncry SPECIES_GEODUDE, 0
	fadescreen FADE_FROM_WHITE
	@ TODO: setlasttalked -1
	@ loadvar VAR_BATTLETYPE, BATTLETYPE_TRAP: Emerald scripted wild battles cannot be run from
	setwildbattle SPECIES_GEODUDE, 21, ITEM_NONE
	dowildbattle
	return

TeamRocketBaseB1F_ExplodingTrap4::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_4, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_VoltorbExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_4
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap5::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_5, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_GeodudeExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_5
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap6::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_6, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_KoffingExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_6
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap7::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_7, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_VoltorbExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_7
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap8::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_8, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_KoffingExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_8
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap9::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_9, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_KoffingExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_9
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap10::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_10, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_VoltorbExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_10
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap11::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_11, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_GeodudeExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_11
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap12::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_12, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_GeodudeExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_12
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap13::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_13, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_GeodudeExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_13
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap14::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_14, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_KoffingExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_14
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap15::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_15, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_VoltorbExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_15
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap16::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_16, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_KoffingExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_16
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap17::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_17, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_VoltorbExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_17
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap18::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_18, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_GeodudeExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_18
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap19::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_19, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_GeodudeExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_19
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap20::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_20, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_VoltorbExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_20
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap21::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_21, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_KoffingExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_21
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap22::
	lockall
	goto_if_set FLAG_EXPLODING_TRAP_22, TeamRocketBaseB1F_NoExplodingTrap
	call TeamRocketBaseB1F_VoltorbExplodingTrap_Call
	setflag FLAG_EXPLODING_TRAP_22
	releaseall
	end

TeamRocketBaseB1FSecretSwitch::
	lockall
	goto_if_set FLAG_TURNED_OFF_SECURITY_CAMERAS, TeamRocketBaseB1FSecretSwitch_SecretSwitchOff
	message TeamRocketBaseB1FSecretSwitchText
	waitmessage
	playse SE_SELECT
	waitbuttonpress
	closemessage
	setflag FLAG_TURNED_OFF_SECURITY_CAMERAS
	setflag FLAG_SECURITY_CAMERA_1
	setflag FLAG_SECURITY_CAMERA_2
	setflag FLAG_SECURITY_CAMERA_3
	setflag FLAG_SECURITY_CAMERA_4
	setflag FLAG_SECURITY_CAMERA_5
	releaseall
	end

TeamRocketBaseB1FSecretSwitch_SecretSwitchOff::
	message TeamRocketBaseB1FSwitchOffText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

TeamRocketBaseB1FSecretSwitchText:
	.string "A secret switch!\n"
	.string "Better press it.$"

TeamRocketBaseB1FSwitchOffText:
	.string "The switch is\n"
	.string "turned off.$"

TeamRocketBaseB1FBookshelf::
	lockall
	goto Crystal_Std_TeamRocketOathScript

TeamRocketBaseB1FSecurityCamera_Text_0:
	.string "It's a PERSIAN\n"
	.string "statue…\p"
	.string "Its eyes are oddly\n"
	.string "shiny.$"
