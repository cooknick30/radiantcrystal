SproutTower_1F_MapScripts::
	.byte 0


SproutTower1FSage1Script::
	msgbox SproutTower1FSage1Script_Text_0, MSGBOX_NPC
	return


SproutTower1FSage2Script::
	msgbox SproutTower1FSage2Script_Text_0, MSGBOX_NPC
	return


SproutTower1FGrannyScript::
	msgbox SproutTower1FGrannyScript_Text_0, MSGBOX_NPC
	return


SproutTower1FTeacherScript::
	msgbox SproutTower1FTeacherScript_Text_0, MSGBOX_NPC
	return


SproutTower1FParlyzHeal::
	finditem ITEM_PARALYZE_HEAL
	return


SproutTower1FStatue::
	msgbox SproutTower1FStatue_Text_0, MSGBOX_SIGN
	return


SproutTower1F_TrainerSageChow::
	trainerbattle_single TRAINER_CHOW, SproutTower1F_SageChowSeenText, SproutTower1F_SageChowBeatenText
	goto SproutTower1F_TrainerSageChow_Script

SproutTower1F_SageChowSeenText:
	.string "We stand guard in\n"
	.string "this tower.\p"
	.string "Here, we express\n"
	.string "our gratitude to\l"
	.string "honor all POKéMON.$"

SproutTower1F_SageChowBeatenText:
	.string "Th-Thank you!$"

SproutTower1F_TrainerSageChow_Script::
	message SproutTower1F_SageChowAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SproutTower1F_SageChowAfterBattleText:
	.string "All living beings\n"
	.string "coexist through\l"
	.string "cooperation.\p"
	.string "We must always be\n"
	.string "thankful for this.$"

SproutTower1FSage1Script_Text_0:
	.string "Only if you reach\n"
	.string "the top will you\l"
	.string "obtain an HM.$"

SproutTower1FSage2Script_Text_0:
	.string "SPROUT TOWER was\n"
	.string "built long ago\p"
	.string "as a place for\n"
	.string "POKéMON training.$"

SproutTower1FGrannyScript_Text_0:
	.string "A BELLSPROUT over\n"
	.string "100 feet tall…\p"
	.string "People say that it\n"
	.string "became the center\l"
	.string "pillar here.$"

SproutTower1FTeacherScript_Text_0:
	.string "See the pillar\n"
	.string "shaking?\p"
	.string "People are train-\n"
	.string "ing upstairs.$"

SproutTower1FStatue_Text_0:
	.string "A POKéMON statue…\p"
	.string "It looks very\n"
	.string "distinguished.$"
