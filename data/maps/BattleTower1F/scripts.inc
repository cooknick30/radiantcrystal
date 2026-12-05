BattleTower1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleTower1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleTower1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
	map_script_2 VAR_SCENE_BATTLE_TOWER_1F, SCENE_BATTLETOWER1F_CHECKSTATE, BattleTower1FCheckStateScene
	.2byte 0


BattleTower1FCooltrainerFScript::
	msgbox BattleTower1FCooltrainerFScript_Text_0, MSGBOX_NPC
	return


BattleTower1FBugCatcherScript::
	msgbox BattleTower1FBugCatcherScript_Text_0, MSGBOX_NPC
	return


BattleTower1FGrannyScript::
	msgbox BattleTower1FGrannyScript_Text_0, MSGBOX_NPC
	return


BattleTower1FCheckStateScene::
	lockall
	setvar VAR_RESULT, 9
	@ TODO: special BattleTowerAction
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTower1FCheckStateScene_SkipEverything
	setvar VAR_RESULT, 2
	@ TODO: special BattleTowerAction
	compare VAR_RESULT, 0
	goto_if_eq BattleTower1FCheckStateScene_SkipEverything
	compare VAR_RESULT, 2
	goto_if_eq BattleTower1FCheckStateScene_LeftWithoutSaving
	compare VAR_RESULT, 3
	goto_if_eq BattleTower1FCheckStateScene_SkipEverything
	compare VAR_RESULT, 4
	goto_if_eq BattleTower1FCheckStateScene_SkipEverything
	message BattleTower1F_Text_WeveBeenWaitingForYou
	waitmessage
	waitbuttonpress
	closemessage
	goto BattleTower1F_Script_ResumeBattleTowerChallenge

BattleTower1FCheckStateScene_SkipEverything::
	setvar VAR_SCENE_BATTLE_TOWER_1F, SCENE_BATTLETOWER1F_NOOP
	goto BattleTower1FNoopScene

BattleTower1FCheckStateScene_LeftWithoutSaving::
	goto BattleTower1F_BattleTower_LeftWithoutSaving

BattleTower1F_Text_WeveBeenWaitingForYou:
	.string "We've been waiting\n"
	.string "for you. This way\p"
	.string "to a BATTLE ROOM,\n"
	.string "please.$"

BattleTower1F_Script_ResumeBattleTowerChallenge::
	closemessage
	setvar VAR_RESULT, 8
	@ TODO: special BattleTowerAction
	goto BattleTower1F_Script_WalkToBattleTowerElevator

BattleTower1FNoopScene::
	releaseall
	end

BattleTower1F_BattleTower_LeftWithoutSaving::
	message BattleTower1F_Text_BattleTower_LeftWithoutSaving
	waitmessage
	waitbuttonpress
	goto BattleTower1F_Script_BattleTowerHopeToServeYouAgain

BattleTower1F_Script_WalkToBattleTowerElevator::
	fadeoutbgm 0
	setvar VAR_SCENE_BATTLE_TOWER_BATTLE_ROOM, SCENE_BATTLETOWERBATTLEROOM_ENTER
	setvar VAR_SCENE_BATTLE_TOWER_ELEVATOR, SCENE_BATTLETOWERELEVATOR_ENTER
	setvar VAR_SCENE_BATTLE_TOWER_HALLWAY, SCENE_BATTLETOWERHALLWAY_ENTER
	@ TODO: follow BATTLETOWER1F_RECEPTIONIST, PLAYER (no follow in this engine yet)
	applymovement 1, BattleTower1F_MovementData_BattleTower1FWalkToElevator
	waitmovement 0
	setvar VAR_RESULT, 10
	@ TODO: special BattleTowerAction
	@ TODO: warpsound
	removeobject 1
	@ TODO: stopfollow (no follow in this engine yet)
	applymovement OBJ_EVENT_ID_PLAYER, BattleTower1F_MovementData_BattleTowerHallwayPlayerEntersBattleRoom
	waitmovement 0
	releaseall
	end

BattleTower1F_Text_BattleTower_LeftWithoutSaving:
	.string "Excuse me!\n"
	.string "You didn't SAVE\p"
	.string "before exiting\n"
	.string "the BATTLE ROOM.\p"
	.string "I'm awfully sorry,\n"
	.string "but your challenge\p"
	.string "will be declared\n"
	.string "invalid.$"

BattleTower1F_Script_BattleTowerHopeToServeYouAgain::
	message BattleTower1F_Text_WeHopeToServeYouAgain
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BattleTower1F_MovementData_BattleTower1FWalkToElevator:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BattleTower1F_MovementData_BattleTowerHallwayPlayerEntersBattleRoom:
	walk_up
	step_end

BattleTower1F_Text_WeHopeToServeYouAgain:
	.string "We hope to serve\n"
	.string "you again.$"

BattleTower1FReceptionistScript::
	lock
	setvar VAR_RESULT, 2
	@ TODO: special BattleTowerAction
	compare VAR_RESULT, 3
	goto_if_eq BattleTower1F_Script_BeatenAllTrainers2
	message BattleTower1F_Text_BattleTowerWelcomesYou
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, 0
	@ TODO: special BattleTowerAction
	compare VAR_RESULT, 0
	goto_if_ne BattleTower1F_Script_Menu_ChallengeExplanationCancel
	goto BattleTower1F_Script_BattleTowerIntroductionYesNo

BattleTower1F_Script_BeatenAllTrainers2::
	message BattleTower1F_Text_CongratulationsYouveBeatenAllTheTrainers
	waitmessage
	goto BattleTower1F_Script_GivePlayerHisPrize

BattleTower1F_Text_BattleTowerWelcomesYou:
	.string "BATTLE TOWER\n"
	.string "welcomes you!\p"
	.string "I could show you\n"
	.string "to a BATTLE ROOM.$"

BattleTower1F_Script_Menu_ChallengeExplanationCancel::
	message BattleTower1F_Text_WantToGoIntoABattleRoom
	waitmessage
	setvar VAR_RESULT, 1
	@ TODO: special Menu_ChallengeExplanationCancel
	compare VAR_RESULT, 1
	goto_if_eq BattleTower1F_Script_ChooseChallenge
	compare VAR_RESULT, 2
	goto_if_eq BattleTower1F_Script_BattleTowerExplanation
	goto BattleTower1F_Script_BattleTowerHopeToServeYouAgain

BattleTower1F_Script_BattleTowerIntroductionYesNo::
	message BattleTower1F_Text_WouldYouLikeToHearAboutTheBattleTower
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTower1F_Script_BattleTowerSkipExplanation
	goto BattleTower1F_Script_BattleTowerExplanation

BattleTower1F_Text_CongratulationsYouveBeatenAllTheTrainers:
	.string "Congratulations!\p"
	.string "You've beaten all\n"
	.string "the trainers!\p"
	.string "For that, you get\n"
	.string "this great prize!\p$"

BattleTower1F_Script_GivePlayerHisPrize::
	setvar VAR_RESULT, 28
	@ TODO: special BattleTowerAction
	setvar VAR_RESULT, 27
	@ TODO: special BattleTowerAction
	compare VAR_RESULT, 18
	goto_if_eq BattleTower1F_Script_YourPackIsStuffedFull
	@ TODO: getitemname STRING_BUFFER_4, USE_SCRIPT_VAR
	@ TODO: giveitem ITEM_FROM_MEM, BATTLETOWER_REWARD_QUANTITY
	setvar VAR_RESULT, FALSE
	message BattleTower1F_Text_PlayerGotFive
	waitmessage
	setvar VAR_RESULT, 29
	@ TODO: special BattleTowerAction
	closemessage
	releaseall
	end

BattleTower1F_Text_WantToGoIntoABattleRoom:
	.string "Want to go into a\n"
	.string "BATTLE ROOM?$"

BattleTower1F_Script_ChooseChallenge::
	setvar VAR_RESULT, 26
	@ TODO: special BattleTowerAction
	@ TODO: special CheckForBattleTowerRules
	compare VAR_RESULT, 0
	goto_if_ne BattleTower1F_Script_WaitButton
	message BattleTower1F_Text_SaveBeforeEnteringBattleRoom
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTower1F_Script_Menu_ChallengeExplanationCancel
	setvar VAR_SCENE_BATTLE_TOWER_1F, SCENE_BATTLETOWER1F_CHECKSTATE
	setvar VAR_RESULT, TRUE
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTower1F_Script_Menu_ChallengeExplanationCancel
	setvar VAR_SCENE_BATTLE_TOWER_1F, SCENE_BATTLETOWER1F_NOOP
	setvar VAR_RESULT, 1
	@ TODO: special BattleTowerAction
	@ TODO: special BattleTowerRoomMenu
	compare VAR_RESULT, 10
	goto_if_eq BattleTower1F_Script_Menu_ChallengeExplanationCancel
	compare VAR_RESULT, 0
	goto_if_ne BattleTower1F_Script_MobileError
	setvar VAR_RESULT, 17
	@ TODO: special BattleTowerAction
	message BattleTower1F_Text_RightThisWayToYourBattleRoom
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_RESULT, 30
	@ TODO: special BattleTowerAction
	goto BattleTower1F_Script_WalkToBattleTowerElevator

BattleTower1F_Script_BattleTowerExplanation::
	message BattleTower1F_Text_BattleTowerIntroduction_2
	waitmessage
	goto BattleTower1F_Script_BattleTowerSkipExplanation

BattleTower1F_Text_WouldYouLikeToHearAboutTheBattleTower:
	.string "Would you like to\n"
	.string "hear about the\l"
	.string "BATTLE TOWER?$"

BattleTower1F_Script_BattleTowerSkipExplanation::
	setvar VAR_RESULT, 1
	@ TODO: special BattleTowerAction
	goto BattleTower1F_Script_Menu_ChallengeExplanationCancel

BattleTower1F_Script_YourPackIsStuffedFull::
	message BattleTower1F_Text_YourPackIsStuffedFull
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BattleTower1F_Text_PlayerGotFive:
	.string "{PLAYER} got five\n"
	.string "{STR_VAR_2}!\p$"

BattleTower1F_Script_WaitButton::
	waitbuttonpress
	closemessage
	releaseall
	end

BattleTower1F_Text_SaveBeforeEnteringBattleRoom:
	.string "Before entering\n"
	.string "the BATTLE ROOM,\p"
	.string "your progress will\n"
	.string "be saved.$"

BattleTower1F_Script_MobileError::
	@ TODO: special BattleTowerMobileError
	closemessage
	releaseall
	end

BattleTower1F_Text_RightThisWayToYourBattleRoom:
	.string "Right this way to\n"
	.string "your BATTLE ROOM.$"

BattleTower1F_Text_BattleTowerIntroduction_2:
	.string "BATTLE TOWER is a\n"
	.string "facility made for\l"
	.string "POKéMON battles.\p"
	.string "Countless POKéMON\n"
	.string "trainers gather\p"
	.string "from all over to\n"
	.string "hold battles in\p"
	.string "specially designed\n"
	.string "BATTLE ROOMS.\p"
	.string "There are many\n"
	.string "BATTLE ROOMS in\l"
	.string "the BATTLE TOWER.\p"
	.string "Each ROOM holds\n"
	.string "seven trainers.\p"
	.string "Beat them all, and\n"
	.string "win a prize.\p"
	.string "To interrupt a\n"
	.string "session, you must\p"
	.string "SAVE. If not, you\n"
	.string "won't be able to\p"
	.string "resume your ROOM\n"
	.string "challenge.\p$"

BattleTower1F_Text_YourPackIsStuffedFull:
	.string "Oops, your PACK is\n"
	.string "stuffed full.\p"
	.string "Please make room\n"
	.string "and come back.$"

BattleTower1FYoungsterScript::
	lock
	faceplayer
	message BattleTower1F_Text_BattleTowerYoungster
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 2, DIR_EAST
	releaseall
	end

BattleTower1F_Text_BattleTowerYoungster:
	.string "Destroyed by the\n"
	.string "first opponent in\p"
	.string "no time at all…\n"
	.string "I'm no good…$"

BattleTower1FRulesSign::
	lockall
	message BattleTower1F_Text_ReadBattleTowerRules
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTower1FRulesSign_skip
	message BattleTower1F_Text_BattleTowerRules
	waitmessage
	waitbuttonpress
	goto BattleTower1FRulesSign_skip

BattleTower1F_Text_ReadBattleTowerRules:
	.string "BATTLE TOWER rules\n"
	.string "are written here.\p"
	.string "Read the rules?$"

BattleTower1FRulesSign_skip::
	closemessage
	releaseall
	end

BattleTower1F_Text_BattleTowerRules:
	.string "Three POKéMON may\n"
	.string "enter battles.\p"
	.string "All three must be\n"
	.string "different.\p"
	.string "The items they\n"
	.string "hold must also be\l"
	.string "different.\p"
	.string "Certain POKéMON\n"
	.string "may also have\p"
	.string "level restrictions\n"
	.string "placed on them.$"

BattleTower1FCooltrainerFScript_Text_0:
	.string "There are lots of\n"
	.string "BATTLE ROOMS, but\p"
	.string "I'm going to win\n"
	.string "them all!$"

BattleTower1FBugCatcherScript_Text_0:
	.string "I'm trying to see\n"
	.string "how far I can go\p"
	.string "using just bug\n"
	.string "POKéMON.\p"
	.string "Don't let there be\n"
	.string "any fire POKéMON…$"

BattleTower1FGrannyScript_Text_0:
	.string "It's a grueling\n"
	.string "task, not being\p"
	.string "able to use items\n"
	.string "in battle.\p"
	.string "Making your\n"
	.string "POKéMON hold items\p"
	.string "is the key to\n"
	.string "winning battles.$"
