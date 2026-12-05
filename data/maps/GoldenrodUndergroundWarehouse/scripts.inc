GoldenrodUndergroundWarehouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodUndergroundWarehouseResetSwitchesCallback_Callback
	.byte 0


GoldenrodUndergroundWarehouseMaxEther::
	finditem ITEM_MAX_ETHER
	return


GoldenrodUndergroundWarehouseUltraBall::
	finditem ITEM_ULTRA_BALL
	return


GoldenrodUndergroundWarehouseResetSwitchesCallback_Callback::
	clearflag FLAG_SWITCH_1
	clearflag FLAG_SWITCH_2
	clearflag FLAG_SWITCH_3
	clearflag FLAG_EMERGENCY_SWITCH
	clearflag FLAG_DOOR_1_OPEN
	clearflag FLAG_DOOR_2_OPEN
	clearflag FLAG_DOOR_3_OPEN
	clearflag FLAG_DOOR_4_OPEN
	clearflag FLAG_DOOR_5_OPEN
	clearflag FLAG_DOOR_6_OPEN
	clearflag FLAG_DOOR_7_OPEN
	clearflag FLAG_DOOR_8_OPEN
	clearflag FLAG_DOOR_9_OPEN
	clearflag FLAG_DOOR_10_OPEN
	clearflag FLAG_DOOR_11_OPEN
	setvar VAR_RESULT, 0
	copyvar VAR_CRYSTAL_UNDERGROUND_SWITCH_POSITIONS, VAR_RESULT
	end

GoldenrodUndergroundWarehouse_TrainerGruntM24::
	trainerbattle_single TRAINER_GRUNT_M_24, GoldenrodUndergroundWarehouse_GruntM24SeenText, GoldenrodUndergroundWarehouse_GruntM24BeatenText
	goto GoldenrodUndergroundWarehouse_TrainerGruntM24_Script

GoldenrodUndergroundWarehouse_GruntM24SeenText:
	.string "How did you get\n"
	.string "this far?\p"
	.string "I guess it can't\n"
	.string "be helped. I'll\l"
	.string "dispose of you.$"

GoldenrodUndergroundWarehouse_GruntM24BeatenText:
	.string "I got disposed of…$"

GoldenrodUndergroundWarehouse_TrainerGruntM24_Script::
	message GoldenrodUndergroundWarehouse_GruntM24AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundWarehouse_GruntM24AfterBattleText:
	.string "TEAM ROCKET will\n"
	.string "keep going, wait-\l"
	.string "ing for the return\l"
	.string "of GIOVANNI.\p"
	.string "We'll do whatever\n"
	.string "it takes.$"

GoldenrodUndergroundWarehouse_TrainerGruntM14::
	trainerbattle_single TRAINER_GRUNT_M_14, GoldenrodUndergroundWarehouse_GruntM14SeenText, GoldenrodUndergroundWarehouse_GruntM14BeatenText
	goto GoldenrodUndergroundWarehouse_TrainerGruntM14_Script

GoldenrodUndergroundWarehouse_GruntM14SeenText:
	.string "You're not going\n"
	.string "any farther!\p"
	.string "I don't show mercy\n"
	.string "to my enemies, not\l"
	.string "even brats!$"

GoldenrodUndergroundWarehouse_GruntM14BeatenText:
	.string "Blast it!$"

GoldenrodUndergroundWarehouse_TrainerGruntM14_Script::
	message GoldenrodUndergroundWarehouse_GruntM14AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundWarehouse_GruntM14AfterBattleText:
	.string "I lost…\p"
	.string "Please forgive me,\n"
	.string "GIOVANNI!$"

GoldenrodUndergroundWarehouse_TrainerGruntM15::
	trainerbattle_single TRAINER_GRUNT_M_15, GoldenrodUndergroundWarehouse_GruntM15SeenText, GoldenrodUndergroundWarehouse_GruntM15BeatenText
	goto GoldenrodUndergroundWarehouse_TrainerGruntM15_Script

GoldenrodUndergroundWarehouse_GruntM15SeenText:
	.string "Hyuck-hyuck-hyuck!\n"
	.string "I remember you!\p"
	.string "You got me good\n"
	.string "at our hideout!$"

GoldenrodUndergroundWarehouse_GruntM15BeatenText:
	.string "Hyuck-hyuck-hyuck!\n"
	.string "So, that's how?$"

GoldenrodUndergroundWarehouse_TrainerGruntM15_Script::
	message GoldenrodUndergroundWarehouse_GruntM15AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundWarehouse_GruntM15AfterBattleText:
	.string "Hyuck-hyuck-hyuck!\n"
	.string "That was a blast!\l"
	.string "I'll remember you!$"

GoldenrodUndergroundWarehouseDirectorScript::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CARD_KEY, GoldenrodUndergroundWarehouseDirectorScript_GotCardKey
	message GoldenrodUndergroundWarehouse_DirectorIntroText
	waitmessage
	waitbuttonpress
	giveitem ITEM_CARD_KEY, 1
	setflag FLAG_RECEIVED_CARD_KEY
	setflag FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_1
	clearflag FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_2
	clearflag FLAG_GOLDENROD_DEPT_STORE_B1F_LAYOUT_3
	message GoldenrodUndergroundWarehouse_DirectorCardKeyText
	waitmessage
	waitbuttonpress
	goto GoldenrodUndergroundWarehouseDirectorScript_GotCardKey

GoldenrodUndergroundWarehouseDirectorScript_GotCardKey::
	message GoldenrodUndergroundWarehouse_DirectorAfterText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodUndergroundWarehouse_DirectorIntroText:
	.string "DIRECTOR: Who?\n"
	.string "What? You came to\l"
	.string "rescue me?\p"
	.string "Thank you!\p"
	.string "The RADIO TOWER!\p"
	.string "What's happening\n"
	.string "there?\p"
	.string "Taken over by TEAM\n"
	.string "ROCKET?\p"
	.string "Here. Take this\n"
	.string "CARD KEY.$"

GoldenrodUndergroundWarehouse_DirectorCardKeyText:
	.string "DIRECTOR: Use that\n"
	.string "to open the shut-\l"
	.string "ters on 3F.$"

GoldenrodUndergroundWarehouse_DirectorAfterText:
	.string "I'm begging you to\n"
	.string "help.\p"
	.string "There's no telling\n"
	.string "what they'll do if\p"
	.string "they control the\n"
	.string "transmitter.\p"
	.string "They may even be\n"
	.string "able to control\p"
	.string "POKéMON using a\n"
	.string "special signal!\p"
	.string "You're the only\n"
	.string "one I can call on.\p"
	.string "Please save the\n"
	.string "RADIO TOWER…\p"
	.string "And all the POKé-\n"
	.string "MON nationwide!$"

GoldenrodUndergroundWarehouseTMSleepTalk::
	lock
	@ TODO: itemball TM_SLEEP_TALK
