BattleTowerBattleRoom_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleTowerBattleRoom_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleTowerBattleRoom_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_BATTLE_TOWER_BATTLE_ROOM, SCENE_BATTLETOWERBATTLEROOM_ENTER, BattleTowerBattleRoomEnterScene
	.2byte 0


BattleTowerBattleRoomEnterScene::
	lockall
	removeobject 1
	goto BattleTowerBattleRoom_Script_BattleRoom

BattleTowerBattleRoom_Script_BattleRoom::
	applymovement OBJ_EVENT_ID_PLAYER, BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomPlayerWalksIn
	waitmovement 0
	goto BattleTowerBattleRoom_Script_BattleRoomLoop

BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomPlayerWalksIn:
	walk_up
	walk_up
	walk_up
	walk_up
	face_right
	step_end

BattleTowerBattleRoom_Script_BattleRoomLoop::
	setvar VAR_RESULT, 1
	@ TODO: special LoadOpponentTrainerAndPokemonWithOTSprite
	clearflag FLAG_BATTLE_TOWER_BATTLE_ROOM_YOUNGSTER
	addobject 1
	@ TODO: warpsound
	waitse
	applymovement 1, BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomOpponentWalksIn
	waitmovement 0
	@ TODO: battletowertext BATTLETOWERTEXT_INTRO
	waitbuttonpress
	closemessage
	@ TODO: special BattleTowerBattle
	fadescreen FADE_TO_WHITE
	compare VAR_RESULT, 0
	goto_if_ne BattleTowerBattleRoom_Script_FailedBattleTowerChallenge
	@ TODO: readmem wNrOfBeatenBattleTowerTrainers
	compare VAR_RESULT, 7
	goto_if_eq BattleTowerBattleRoom_Script_BeatenAllTrainers
	applymovement 1, BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomOpponentWalksOut
	waitmovement 0
	@ TODO: warpsound
	removeobject 1
	applymovement 2, BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomReceptionistWalksToPlayer
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomPlayerTurnsToFaceReceptionist
	waitmovement 0
	message BattleTowerBattleRoom_Text_YourMonWillBeHealedToFullHealth
	waitmessage
	waitbuttonpress
	closemessage
	playbgm MUS_HEAL, FALSE
	fadescreen FADE_TO_WHITE
	@ TODO: special LoadMapPalettes
	delay 120
	fadescreen FADE_FROM_WHITE
	fadedefaultbgm
	message BattleTowerBattleRoom_Text_NextUpOpponentNo
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTowerBattleRoom_Script_DontBattleNextOpponent
	goto BattleTowerBattleRoom_Script_ContinueAndBattleNextOpponent

BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomOpponentWalksIn:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	face_left
	step_end

BattleTowerBattleRoom_Script_FailedBattleTowerChallenge::
	delay 120
	@ TODO: special BattleTowerFade
	warp MAP_BATTLE_TOWER_1F, 255, 7, 7
	waitstate
	setvar VAR_RESULT, 4
	@ TODO: special BattleTowerAction
	message BattleTowerBattleRoom_Text_ThanksForVisiting
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BattleTowerBattleRoom_Script_BeatenAllTrainers::
	delay 120
	@ TODO: special BattleTowerFade
	warp MAP_BATTLE_TOWER_1F, 255, 7, 7
	waitstate
	goto BattleTowerBattleRoom_Script_BeatenAllTrainers2

BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomOpponentWalksOut:
	face_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomReceptionistWalksToPlayer:
	walk_slow_right
	walk_slow_right
	walk_slow_up
	walk_slow_up
	step_end

BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomPlayerTurnsToFaceReceptionist:
	face_down
	step_end

BattleTowerBattleRoom_Text_YourMonWillBeHealedToFullHealth:
	.string "Your POKéMON will\n"
	.string "be healed to full\l"
	.string "health.$"

BattleTowerBattleRoom_Text_NextUpOpponentNo:
	.string "Next up, opponent\n"
	.string "no.{STR_VAR_1}. Ready?$"

BattleTowerBattleRoom_Script_DontBattleNextOpponent::
	message BattleTowerBattleRoom_Text_SaveAndEndTheSession
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTowerBattleRoom_Script_DontSaveAndEndTheSession
	setvar VAR_RESULT, 7
	@ TODO: special BattleTowerAction
	setvar VAR_RESULT, 31
	@ TODO: special BattleTowerAction
	setvar VAR_RESULT, 3
	@ TODO: special BattleTowerAction
	playse SE_SAVE
	waitse
	fadescreen FADE_TO_WHITE
	@ TODO: special Reset
	goto BattleTowerBattleRoom_Script_DontSaveAndEndTheSession

BattleTowerBattleRoom_Script_ContinueAndBattleNextOpponent::
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomPlayerTurnsToFaceNextOpponent
	waitmovement 0
	applymovement 2, BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomReceptionistWalksAway
	waitmovement 0
	goto BattleTowerBattleRoom_Script_BattleRoomLoop

BattleTowerBattleRoom_Text_ThanksForVisiting:
	.string "Thanks for\n"
	.string "visiting!$"

BattleTowerBattleRoom_Script_BeatenAllTrainers2::
	message BattleTowerBattleRoom_Text_CongratulationsYouveBeatenAllTheTrainers
	waitmessage
	goto BattleTowerBattleRoom_Script_GivePlayerHisPrize

BattleTowerBattleRoom_Text_SaveAndEndTheSession:
	.string "SAVE and end the\n"
	.string "session?$"

BattleTowerBattleRoom_Script_DontSaveAndEndTheSession::
	message BattleTowerBattleRoom_Text_CancelYourBattleRoomChallenge
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTowerBattleRoom_Script_ContinueAndBattleNextOpponent
	setvar VAR_RESULT, 4
	@ TODO: special BattleTowerAction
	setvar VAR_RESULT, 6
	@ TODO: special BattleTowerAction
	closemessage
	fadescreen FADE_TO_WHITE
	warp MAP_BATTLE_TOWER_1F, 255, 7, 7
	waitstate
	goto BattleTowerBattleRoom_Script_BattleTowerHopeToServeYouAgain

BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomPlayerTurnsToFaceNextOpponent:
	face_right
	step_end

BattleTowerBattleRoom_MovementData_BattleTowerBattleRoomReceptionistWalksAway:
	walk_slow_down
	walk_slow_down
	walk_slow_left
	walk_slow_left
	face_right
	step_end

BattleTowerBattleRoom_Text_CongratulationsYouveBeatenAllTheTrainers:
	.string "Congratulations!\p"
	.string "You've beaten all\n"
	.string "the trainers!\p"
	.string "For that, you get\n"
	.string "this great prize!\p$"

BattleTowerBattleRoom_Script_GivePlayerHisPrize::
	setvar VAR_RESULT, 28
	@ TODO: special BattleTowerAction
	setvar VAR_RESULT, 27
	@ TODO: special BattleTowerAction
	compare VAR_RESULT, 18
	goto_if_eq BattleTowerBattleRoom_Script_YourPackIsStuffedFull
	@ TODO: getitemname STRING_BUFFER_4, USE_SCRIPT_VAR
	@ TODO: giveitem ITEM_FROM_MEM, BATTLETOWER_REWARD_QUANTITY
	setvar VAR_RESULT, FALSE
	message BattleTowerBattleRoom_Text_PlayerGotFive
	waitmessage
	setvar VAR_RESULT, 29
	@ TODO: special BattleTowerAction
	closemessage
	releaseall
	end

BattleTowerBattleRoom_Text_CancelYourBattleRoomChallenge:
	.string "Cancel your BATTLE\n"
	.string "ROOM challenge?$"

BattleTowerBattleRoom_Script_BattleTowerHopeToServeYouAgain::
	message BattleTowerBattleRoom_Text_WeHopeToServeYouAgain
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BattleTowerBattleRoom_Script_YourPackIsStuffedFull::
	message BattleTowerBattleRoom_Text_YourPackIsStuffedFull
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BattleTowerBattleRoom_Text_PlayerGotFive:
	.string "{PLAYER} got five\n"
	.string "{STR_VAR_2}!\p$"

BattleTowerBattleRoom_Text_WeHopeToServeYouAgain:
	.string "We hope to serve\n"
	.string "you again.$"

BattleTowerBattleRoom_Text_YourPackIsStuffedFull:
	.string "Oops, your PACK is\n"
	.string "stuffed full.\p"
	.string "Please make room\n"
	.string "and come back.$"

BattleTowerBattleRoom_ObjectEvent::
	lock
	faceplayer
	message BattleTowerBattleRoom_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BattleTowerBattleRoom_ObjectEventText:
	.string "Object event$"
