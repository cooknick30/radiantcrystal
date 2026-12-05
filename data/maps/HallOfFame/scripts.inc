HallOfFame_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, HallOfFame_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

HallOfFame_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_HALL_OF_FAME, SCENE_HALLOFFAME_ENTER, HallOfFameEnterScene
	.2byte 0


HallOfFameEnterScene::
	lockall
	goto HallOfFameEnterScript

HallOfFameEnterScript::
	@ TODO: follow HALLOFFAME_LANCE, PLAYER (no follow in this engine yet)
	applymovement 1, HallOfFame_WalkUpWithLance
	waitmovement 0
	@ TODO: stopfollow (no follow in this engine yet)
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message HallOfFame_LanceText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_NORTH
	applymovement OBJ_EVENT_ID_PLAYER, HallOfFame_SlowlyApproachMachine
	waitmovement 0
	setvar VAR_SCENE_HALL_OF_FAME, SCENE_HALLOFFAME_NOOP
	delay 30
	setvar VAR_RESULT, 2
	@ TODO: special HealMachineAnim
	setflag FLAG_BEAT_ELITE_FOUR
	setflag FLAG_TELEPORT_GUY
	setflag FLAG_RIVAL_SPROUT_TOWER
	clearflag FLAG_RED_IN_MT_SILVER
	setflag FLAG_OLIVINE_PORT_SPRITES_BEFORE_HALL_OF_FAME
	clearflag FLAG_OLIVINE_PORT_SPRITES_AFTER_HALL_OF_FAME
	setvar VAR_SCENE_SPROUT_TOWER_3F, SCENE_SPROUTTOWER3F_NOOP
	special HealPlayerParty
	goto_if_set FLAG_GOT_SS_TICKET_FROM_ELM, HallOfFameEnterScript_SkipPhoneCall
	@ TODO: specialphonecall SPECIALCALL_SSTICKET
	goto HallOfFameEnterScript_SkipPhoneCall

HallOfFame_WalkUpWithLance:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	face_left
	step_end

HallOfFame_LanceText:
	.string "LANCE: It's been a\n"
	.string "long time since I\l"
	.string "last came here.\p"
	.string "This is where we\n"
	.string "honor the LEAGUE\p"
	.string "CHAMPIONS for all\n"
	.string "eternity.\p"
	.string "Their courageous\n"
	.string "POKéMON are also\l"
	.string "inducted.\p"
	.string "Here today, we\n"
	.string "witnessed the rise\p"
	.string "of a new LEAGUE\n"
	.string "CHAMPION--a\p"
	.string "trainer who feels\n"
	.string "compassion for,\p"
	.string "and trust toward,\n"
	.string "all POKéMON.\p"
	.string "A trainer who\n"
	.string "succeeded through\p"
	.string "perseverance and\n"
	.string "determination.\p"
	.string "The new LEAGUE\n"
	.string "CHAMPION who has\p"
	.string "all the makings\n"
	.string "of greatness!\p"
	.string "{PLAYER}, allow me\n"
	.string "to register you\p"
	.string "and your partners\n"
	.string "as CHAMPIONS!$"

HallOfFame_SlowlyApproachMachine:
	walk_slow_up
	step_end

HallOfFameEnterScript_SkipPhoneCall::
	@ TODO: halloffame
	releaseall
	end

HallOfFame_ObjectEvent::
	lock
	faceplayer
	message HallOfFame_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

HallOfFame_ObjectEventText:
	.string "Object event$"
