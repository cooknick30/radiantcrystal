SproutTower_3F_MapScripts::
	.byte 0


SproutTower3FPotion::
	finditem ITEM_POTION
	return


SproutTower3FEscapeRope::
	finditem ITEM_ESCAPE_ROPE
	return


SproutTower3FStatue::
	msgbox SproutTower3FStatue_Text_0, MSGBOX_SIGN
	return


SproutTower3FPainting::
	msgbox SproutTower3FPainting_Text_0, MSGBOX_SIGN
	return


SproutTower3F_TrainerSageJin::
	trainerbattle_single TRAINER_JIN, SproutTower3F_SageJinSeenText, SproutTower3F_SageJinBeatenText
	goto SproutTower3F_TrainerSageJin_Script

SproutTower3F_SageJinSeenText:
	.string "I train to find\n"
	.string "enlightenment in\l"
	.string "POKéMON!$"

SproutTower3F_SageJinBeatenText:
	.string "My training is\n"
	.string "incomplete…$"

SproutTower3F_TrainerSageJin_Script::
	message SproutTower3F_SageJinAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SproutTower3F_SageJinAfterBattleText:
	.string "As POKéMON grow\n"
	.string "stronger, so does\l"
	.string "the trainer.\p"
	.string "No, wait. As the\n"
	.string "trainer grows\p"
	.string "stronger, so do\n"
	.string "the POKéMON.$"

SproutTower3F_TrainerSageTroy::
	trainerbattle_single TRAINER_TROY, SproutTower3F_SageTroySeenText, SproutTower3F_SageTroyBeatenText
	goto SproutTower3F_TrainerSageTroy_Script

SproutTower3F_SageTroySeenText:
	.string "Let me see how\n"
	.string "much you trust\l"
	.string "your POKéMON.$"

SproutTower3F_SageTroyBeatenText:
	.string "Yes, your trust is\n"
	.string "real!$"

SproutTower3F_TrainerSageTroy_Script::
	message SproutTower3F_SageTroyAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SproutTower3F_SageTroyAfterBattleText:
	.string "It is not far to\n"
	.string "the ELDER.$"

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

SproutTower3F_SageLiSeenText:
	.string "So good of you to\n"
	.string "come here!\p"
	.string "SPROUT TOWER is a\n"
	.string "place of training.\p"
	.string "People and POKéMON\n"
	.string "test their bonds\p"
	.string "to build a bright\n"
	.string "future together.\p"
	.string "I am the final\n"
	.string "test.\p"
	.string "Allow me to check\n"
	.string "the ties between\p"
	.string "your POKéMON and\n"
	.string "you!$"

SproutTower3F_SageLiBeatenText:
	.string "Ah, excellent!$"

SproutTower3F_SageLiTakeThisFlashText:
	.string "You and your POKé-\n"
	.string "MON should have\p"
	.string "no problem using\n"
	.string "this move.\p"
	.string "Take this FLASH\n"
	.string "HM.$"

SproutTower3F_SageLiFlashExplanationText:
	.string "FLASH illuminates\n"
	.string "even the darkest\l"
	.string "of all places.\p"
	.string "But to use it out\n"
	.string "of battle, you\p"
	.string "need the BADGE\n"
	.string "from VIOLET's GYM.$"

SproutTower3F_SageLiAfterBattleText:
	.string "I hope you learn\n"
	.string "and grow from your\l"
	.string "journey.$"

SproutTower3F_TrainerSageNeal::
	trainerbattle_single TRAINER_NEAL, SproutTower3F_SageNealSeenText, SproutTower3F_SageNealBeatenText
	goto SproutTower3F_TrainerSageNeal_Script

SproutTower3F_SageNealSeenText:
	.string "The ELDER's HM\n"
	.string "lights even pitch-\l"
	.string "black darkness.$"

SproutTower3F_SageNealBeatenText:
	.string "It is my head that\n"
	.string "is bright!$"

SproutTower3F_TrainerSageNeal_Script::
	message SproutTower3F_SageNealAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SproutTower3F_SageNealAfterBattleText:
	.string "Let there be light\n"
	.string "on your journey.$"

SproutTower3F_ObjectEvent::
	lock
	faceplayer
	message SproutTower3F_ObjectEventText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SproutTower3F_ObjectEventText:
	.string "Object event$"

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
	@ TODO: special FadeOutToBlack
	removeobject 7
	waitse
	@ TODO: special FadeInFromBlack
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

SproutTower3F_SproutTowerElderLecturesRivalText:
	.string "ELDER: You are in-\n"
	.string "deed skilled as a\l"
	.string "trainer.\p"
	.string "As promised, here\n"
	.string "is your HM.\p"
	.string "But let me say\n"
	.string "this: You should\p"
	.string "treat your\n"
	.string "POKéMON better.\p"
	.string "The way you battle\n"
	.string "is far too harsh.\p"
	.string "POKéMON are not\n"
	.string "tools of war…$"

SproutTower3FRivalLeavesElderMovement:
	walk_right
	walk_down
	step_end

SproutTower3F_SproutTowerRivalOnlyCareAboutStrongText:
	.string "…\n"
	.string "…Humph!\p"
	.string "He claims to be\n"
	.string "the ELDER but\l"
	.string "he's weak.\p"
	.string "It stands to\n"
	.string "reason.\p"
	.string "I'd never lose to\n"
	.string "fools who babble\p"
	.string "about being nice\n"
	.string "to POKéMON.\p"
	.string "I only care about\n"
	.string "strong POKéMON\l"
	.string "that can win.\p"
	.string "I really couldn't\n"
	.string "care less about\l"
	.string "weak POKéMON.$"

SproutTower3F_SproutTowerRivalUsedEscapeRopeText:
	.string "{RIVAL} used an\n"
	.string "ESCAPE ROPE!$"

SproutTower3FStatue_Text_0:
	.string "A POKéMON statue…\p"
	.string "It looks very\n"
	.string "distinguished.$"

SproutTower3FPainting_Text_0:
	.string "It's a powerful\n"
	.string "painting of a\l"
	.string "BELLSPROUT.$"
