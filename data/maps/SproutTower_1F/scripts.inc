SproutTower_1F_MapScripts::
	.byte 0


SproutTower1FSage1Script::
	msgbox SproutTower1F_Text_SproutTower1FSage1Text, MSGBOX_NPC
	return


SproutTower1FSage2Script::
	msgbox SproutTower1F_Text_SproutTower1FSage2Text, MSGBOX_NPC
	return


SproutTower1FGrannyScript::
	msgbox SproutTower1F_Text_SproutTower1FGrannyText, MSGBOX_NPC
	return


SproutTower1FTeacherScript::
	msgbox SproutTower1F_Text_SproutTower1FTeacherText, MSGBOX_NPC
	return


SproutTower1FParlyzHeal::
	finditem ITEM_PARALYZE_HEAL
	return


SproutTower1FStatue::
	msgbox SproutTower1F_Text_SproutTower1FStatueText, MSGBOX_SIGN
	return


SproutTower1F_TrainerSageChow::
	trainerbattle_single TRAINER_CHOW, SproutTower1F_SageChowSeenText, SproutTower1F_SageChowBeatenText
	goto SproutTower1F_TrainerSageChow_Script



SproutTower1F_TrainerSageChow_Script::
	message SproutTower1F_SageChowAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
