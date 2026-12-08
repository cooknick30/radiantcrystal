SproutTower_3F_MapScripts::
	.byte 0


SproutTower3FPotion::
	finditem ITEM_POTION
	return


SproutTower3FEscapeRope::
	finditem ITEM_ESCAPE_ROPE
	return


SproutTower3FStatue::
	msgbox SproutTower3F_Text_SproutTower3FStatueText, MSGBOX_SIGN
	return


SproutTower3FPainting::
	msgbox SproutTower3F_Text_SproutTower3FPaintingText, MSGBOX_SIGN
	return


SproutTower3F_TrainerSageJin::
	trainerbattle_single TRAINER_JIN, SproutTower3F_SageJinSeenText, SproutTower3F_SageJinBeatenText
	goto SproutTower3F_TrainerSageJin_Script



SproutTower3F_TrainerSageJin_Script::
	message SproutTower3F_SageJinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SproutTower3F_TrainerSageTroy::
	trainerbattle_single TRAINER_TROY, SproutTower3F_SageTroySeenText, SproutTower3F_SageTroyBeatenText
	goto SproutTower3F_TrainerSageTroy_Script



SproutTower3F_TrainerSageTroy_Script::
	message SproutTower3F_SageTroyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SproutTower3F_SageLiScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HM05_FLASH, SproutTower3F_SageLiScript_GotFlash
	message SproutTower3F_SageLiSeenText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_LI, SproutTower3F_SageLiBeatenText
	message SproutTower3F_SageLiTakeThisFlashText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HM05_FLASH, 1
	setflag FLAG_GOT_HM05_FLASH
	setflag FLAG_BEAT_SAGE_LI
	message SproutTower3F_SageLiFlashExplanationText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SproutTower3F_SageLiScript_GotFlash::
	message SproutTower3F_SageLiAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end






SproutTower3F_TrainerSageNeal::
	trainerbattle_single TRAINER_NEAL, SproutTower3F_SageNealSeenText, SproutTower3F_SageNealBeatenText
	goto SproutTower3F_TrainerSageNeal_Script



SproutTower3F_TrainerSageNeal_Script::
	message SproutTower3F_SageNealAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SproutTower3F_ObjectEvent::
	lock
	faceplayer
	message SproutTower3F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


SproutTower3FRivalScene::
	lockall
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	applymovement OBJ_EVENT_ID_PLAYER, Crystal_Movement_EmoteShock
	waitmovement 0
	fadeoutbgm 0
	playse SE_SELECT
	playse SE_ELEVATOR
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 19
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	delay 30
	playse SE_SELECT
	playse SE_ELEVATOR
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 19
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	applymovement OBJ_EVENT_ID_PLAYER, SproutTower3FPlayerApproachesRivalMovement
	waitmovement 0
	applymovement 7, SproutTower3FRivalApproachesElderMovement
	waitmovement 0
	message SproutTower3F_SproutTowerElderLecturesRivalText
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 7, Crystal_Movement_EmoteShock
	waitmovement 0
	turnobject 7, DIR_SOUTH
	delay 30
	applymovement 7, SproutTower3FRivalLeavesElderMovement
	waitmovement 0
	playbgm MUS_ENCOUNTER_RIVAL, FALSE
	message SproutTower3F_SproutTowerRivalOnlyCareAboutStrongText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 7, DIR_NORTH
	message SproutTower3F_SproutTowerRivalUsedEscapeRopeText
	waitmessage
	delay 30
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_BLACK
	removeobject 7
	waitse
	fadescreen FADE_FROM_BLACK
	setvar VAR_SCENE_SPROUT_TOWER_3F, SCENE_SPROUTTOWER3F_NOOP
	fadedefaultbgm
	releaseall
	end

SproutTower3FPlayerApproachesRivalMovement:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SproutTower3FRivalApproachesElderMovement:
	walk_up
	step_end


SproutTower3FRivalLeavesElderMovement:
	@ from below the Elder (9,4) to the square above the player (11,6)
	walk_down
	walk_right
	walk_right
	walk_down
	step_end
