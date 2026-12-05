EcruteakTinTowerEntrance_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakTinTowerEntranceInitializeSagesCallback_Callback
	.byte 0


EcruteakTinTowerEntranceGrampsScript::
	msgbox EcruteakTinTowerEntranceGrampsScript_Text_0, MSGBOX_NPC
	return


EcruteakTinTowerEntranceInitializeSagesCallback_Callback::
	goto_if_set FLAG_FOUGHT_SUICUNE, EcruteakTinTowerEntranceInitializeSagesCallback_DontBlockTower_Callback
	goto_if_set FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER, EcruteakTinTowerEntranceInitializeSagesCallback_DontBlockTower_Callback
	goto_if_set FLAG_CLEARED_RADIO_TOWER, EcruteakTinTowerEntranceInitializeSagesCallback_BlockTower_Callback
	end

EcruteakTinTowerEntranceInitializeSagesCallback_DontBlockTower_Callback::
	clearflag FLAG_ECRUTEAK_TIN_TOWER_ENTRANCE_WANDERING_SAGE
	end

EcruteakTinTowerEntranceInitializeSagesCallback_BlockTower_Callback::
	clearflag FLAG_RANG_CLEAR_BELL_1
	setflag FLAG_RANG_CLEAR_BELL_2
	setflag FLAG_ECRUTEAK_TIN_TOWER_ENTRANCE_WANDERING_SAGE
	@ TODO: checkitem CLEAR_BELL
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_ne EcruteakTinTowerEntranceInitializeSagesCallback_NoClearBell_Callback
	setvar VAR_SCENE_ECRUTEAK_TIN_TOWER_ENTRANCE, SCENE_ECRUTEAKTINTOWERENTRANCE_SAGE_BLOCKS
	goto EcruteakTinTowerEntranceInitializeSagesCallback_NoClearBell_Callback

EcruteakTinTowerEntranceInitializeSagesCallback_NoClearBell_Callback::
	end

EcruteakTinTowerEntranceSageScript::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_RADIO_TOWER, EcruteakTinTowerEntranceSageScript_CheckForClearBell
	goto_if_set FLAG_BADGE04_GET, EcruteakTinTowerEntranceSageScript_BlockPassage_GotFogBadge
	message EcruteakTinTowerEntranceSageText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakTinTowerEntranceSageScript_CheckForClearBell::
	goto_if_set FLAG_KOJI_ALLOWS_YOU_PASSAGE_TO_TIN_TOWER, EcruteakTinTowerEntranceSageScript_AllowedThrough
	goto_if_set FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1, EcruteakTinTowerEntranceSageScript_RangClearBell
	@ TODO: checkitem CLEAR_BELL
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_ne EcruteakTinTowerEntranceSageScript_GotClearBell
	message EcruteakTinTowerEntranceSageText_NoClearBell
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakTinTowerEntranceSageScript_BlockPassage_GotFogBadge::
	message EcruteakTinTowerEntranceSageText_GotFogBadge
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakTinTowerEntranceSageText:
	.string "TIN TOWER is off\n"
	.string "limits to anyone\p"
	.string "without ECRUTEAK\n"
	.string "GYM's BADGE.\p"
	.string "Sorry, but you'll\n"
	.string "have to leave.$"

EcruteakTinTowerEntranceSageScript_AllowedThrough::
	message EcruteakTinTowerEntranceSageText_PleaseDoGoOn
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakTinTowerEntranceSageScript_RangClearBell::
	message EcruteakTinTowerEntranceSageText_HeardClearBell
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakTinTowerEntranceSageScript_GotClearBell::
	message EcruteakTinTowerEntranceSageText_HearsClearBell
	waitmessage
	waitbuttonpress
	closemessage
	setvar VAR_SCENE_ECRUTEAK_TIN_TOWER_ENTRANCE, SCENE_ECRUTEAKTINTOWERENTRANCE_NOOP
	setflag FLAG_RANG_CLEAR_BELL_2
	clearflag FLAG_RANG_CLEAR_BELL_1
	setflag FLAG_TEMPORARY_UNTIL_MAP_RELOAD_1
	releaseall
	end

EcruteakTinTowerEntranceSageText_NoClearBell:
	.string "A momentous event\n"
	.string "has occurred.\p"
	.string "I beg your pardon,\n"
	.string "but I must ask you\l"
	.string "to leave.\p"
	.string "…What soothes the\n"
	.string "soul…\p"
	.string "The WISE TRIO say\n"
	.string "things that are so\p"
	.string "very difficult to\n"
	.string "understand…$"

EcruteakTinTowerEntranceSageText_GotFogBadge:
	.string "TIN TOWER is off\n"
	.string "limits to anyone\p"
	.string "without ECRUTEAK\n"
	.string "GYM's BADGE.\p"
	.string "Ah!\p"
	.string "ECRUTEAK's GYM\n"
	.string "BADGE! Please, go\l"
	.string "right through.$"

EcruteakTinTowerEntranceSageText_PleaseDoGoOn:
	.string "Please, do go on.$"

EcruteakTinTowerEntranceSageText_HeardClearBell:
	.string "That bell's chime\n"
	.string "is indicative of\l"
	.string "the bearer's soul.\p"
	.string "You…\p"
	.string "You may be able to\n"
	.string "make it through\l"
	.string "TIN TOWER.\p"
	.string "Please, do go on.$"

EcruteakTinTowerEntranceSageText_HearsClearBell:
	.string "A momentous event\n"
	.string "has occurred.\p"
	.string "I beg your pardon,\n"
	.string "but I must ask you\l"
	.string "to leave.\p"
	.string "………………\p"
	.string "Ah!\p"
	.string "The sound of that\n"
	.string "CLEAR BELL!\p"
	.string "It… It's sublime!\p"
	.string "I've never heard\n"
	.string "so beautiful a\l"
	.string "sound before!\p"
	.string "That bell's chime\n"
	.string "is indicative of\l"
	.string "the bearer's soul.\p"
	.string "You…\p"
	.string "You may be able to\n"
	.string "make it through\l"
	.string "TIN TOWER.\p"
	.string "Please, do go on.$"

EcruteakTinTowerEntranceWanderingSageScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_CLEAR_BELL, EcruteakTinTowerEntranceWanderingSageScript_GotClearBell
	message EcruteakTinTowerEntranceWanderingSageText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakTinTowerEntranceWanderingSageScript_GotClearBell::
	message EcruteakTinTowerEntranceWanderingSageText_GotClearBell
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

EcruteakTinTowerEntranceWanderingSageText:
	.string "The TIN TOWER\n"
	.string "ahead is a nine-\p"
	.string "tier tower of\n"
	.string "divine beauty.\p"
	.string "It soothes the\n"
	.string "soul of all who\l"
	.string "see it.$"

EcruteakTinTowerEntranceWanderingSageText_GotClearBell:
	.string "The TIN TOWER\n"
	.string "shook! A POKéMON\p"
	.string "must have returned\n"
	.string "to the top!$"

EcruteakTinTowerEntranceSageBlocksLeft::
	lockall
	goto_if_set FLAG_RANG_CLEAR_BELL_2, EcruteakTinTowerEntranceAlreadyBlocked
	applymovement 2, EcruteakTinTowerEntranceSageBlocksLeftMovement
	waitmovement 0
	setobjectxyperm 1, 4, 6
	clearflag FLAG_RANG_CLEAR_BELL_1
	addobject 1
	delay 10
	removeobject 2
	releaseall
	end

EcruteakTinTowerEntranceAlreadyBlocked::
	releaseall
	end

EcruteakTinTowerEntranceSageBlocksLeftMovement:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	face_down
	step_end

EcruteakTinTowerEntranceSageBlocksRight::
	lockall
	goto_if_set FLAG_RANG_CLEAR_BELL_1, EcruteakTinTowerEntranceAlreadyBlocked
	applymovement 1, EcruteakTinTowerEntranceSageBlocksRightMovement
	waitmovement 0
	setobjectxyperm 2, 5, 6
	clearflag FLAG_RANG_CLEAR_BELL_2
	addobject 2
	delay 10
	removeobject 1
	releaseall
	end

EcruteakTinTowerEntranceSageBlocksRightMovement:
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	face_down
	step_end

EcruteakTinTowerEntranceGrampsScript_Text_0:
	.string "Two towers…\n"
	.string "Two POKéMON…\p"
	.string "But when one\n"
	.string "burned down, both\p"
	.string "POKéMON flew away,\n"
	.string "never to return.$"
