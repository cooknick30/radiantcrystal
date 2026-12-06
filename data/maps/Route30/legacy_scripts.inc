@ The engine's own scripts for this map before it was reconverted from
@ pokecrystal. Kept because engine code and shared scripts call them.

Route30_LegacyMapScripts:: @ 81EC0E0
	.byte 0

Route30_EventScript_Directions::
	msgbox Route30_Text_Directions, MSGBOX_SIGN
	end

Route30_EventScript_MrPokemonsHouseAhead::
	msgbox Route30_Text_MrPokemonsHouseAhead, MSGBOX_SIGN
	end

Route30_EventScript_MrPokemonsHouse::
	msgbox Route30_Text_MrPokemonsHouse, MSGBOX_SIGN
	end

Route30_EventScript_TrainerTips::
	msgbox Route30_Text_TrainerTips, MSGBOX_SIGN
	end

Route30_EventScript_NotATrainerGirl::
	msgbox Route30_Text_NotATrainerShh, MSGBOX_NPC
	end

Route30_EventScript_DirectionsBoy::
	lock
	faceplayer
	goto_if_set FLAG_ADVENTURE_STARTED, Route30_EventScript_DirectionsBoyPostEgg
	msgbox Route30_Text_DirectionsBoy
	release
	end

Route30_EventScript_DirectionsBoyPostEgg:
	msgbox Route30_Text_DirectionsBoyPostEgg
	release
	end

Route30_EventScript_BattlingYoungster::
	lock
	waitse
	playbgm MUS_VS_JOHTO_TRAINER, 0
	message Route30_Text_BattlingYoungster_UseTackle
	waitmessage
	delay 30
	closemessage
	playse SE_M_COMET_PUNCH
	applymovement 7, Route30_Movement_RattataTackle
	waitmovement 0
	faceplayer
	msgbox Route30_Text_BattlingYoungster_LeaveMeAlone
	closemessage
	turnobject VAR_LAST_TALKED, 2
	playse SE_M_COMET_PUNCH
	applymovement 6, Route30_Movement_OtherRattataTackle
	waitmovement 0
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

Route30_Movement_RattataTackle:
	lock_facing_direction
	walk_fast_up
	walk_fast_down
	unlock_facing_direction
	step_end

Route30_Movement_OtherRattataTackle:
	lock_facing_direction
	walk_fast_down
	walk_fast_up
	unlock_facing_direction
	step_end

Route30_EventScript_Trainer_Joey::
	trainerbattle_single TRAINER_JOEY_1, Trainer_Text_Joey_See, Trainer_Text_Joey_Beat
	setvar VAR_0x8008, 0
	call CrystalPhoneNpcScript
	release
	end

Route30_EventScript_Trainer_Mikey::
	trainerbattle_single TRAINER_MIKEY, Trainer_Text_Mikey_See, Trainer_Text_Mikey_Beat
	msgbox Trainer_Text_Mikey_After, MSGBOX_AUTOCLOSE
	end

Route30_EventScript_Trainer_Don::
	trainerbattle_single TRAINER_DON, Trainer_Text_Don_See, Trainer_Text_Don_Beat
	msgbox Trainer_Text_Don_After, MSGBOX_AUTOCLOSE
	end

Route30_Text_DirectionsBoy:
	.string "MR. POKéMON's house?\n"
	.string "It's a bit farther ahead.$"

Route30_Text_DirectionsBoyPostEgg:
	.string "Everyone's having fun battling!\n"
	.string "You should too!$"

Route30_Text_NotATrainerShh:
	.string "I'm not a TRAINER.\p"
	.string "But if you look one in the eyes,\n"
	.string "prepare to battle.$"

Route30_Text_BattlingYoungster_UseTackle:
	.string "Go, RATTATA!\p"
	.string "TACKLE!$"

Route30_Text_BattlingYoungster_LeaveMeAlone:
	.string "What? This is a big battle!\n"
	.string "Leave me alone!$"

Route30_Text_Directions:
	.string "ROUTE 30\n"
	.string "VIOLET CITY - CHERRYGROVE CITY$"

Route30_Text_MrPokemonsHouseAhead:
	.string "MR. POKéMON'S HOUSE\n"
	.string "STRAIGHT AHEAD!$"

Route30_Text_MrPokemonsHouse:
	.string "MR. POKéMON'S HOUSE$"

Route30_Text_TrainerTips:
	.string "TRAINER TIPS\p"
	.string "There's no stealing of other\n"
	.string "people's POKéMON!\p"
	.string "POKé BALLS are to be thrown only\n"
	.string "at wild POKéMON!$"
