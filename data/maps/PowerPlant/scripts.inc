PowerPlant_MapScripts::
	.byte 0


PowerPlantOfficerScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, PowerPlantOfficerScript_ReturnedMachinePart
	goto_if_set FLAG_MET_MANAGER_AT_POWER_PLANT, PowerPlantOfficerScript_MetManager
	message PowerPlantOfficer1AThiefBrokeInText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantOfficerScript_ReturnedMachinePart::
	message PowerPlantOfficer1HaveToBeefUpSecurityText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantOfficerScript_MetManager::
	message PowerPlantOfficer1CouldIAskForYourCooperationText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantOfficer1AThiefBrokeInText:
	.string "A thief broke into\n"
	.string "the POWER PLANT…\p"
	.string "What is the world\n"
	.string "coming to?$"

PowerPlantOfficer1HaveToBeefUpSecurityText:
	.string "We'll have to beef\n"
	.string "up our security\l"
	.string "presence.$"

PowerPlantOfficer1CouldIAskForYourCooperationText:
	.string "Could I ask for\n"
	.string "your cooperation?$"

PowerPlantGymGuide1Script::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, PowerPlantGymGuide1Script_ReturnedMachinePart
	message PowerPlantGymGuide1SomeoneStoleAPartText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantGymGuide1Script_ReturnedMachinePart::
	message PowerPlantGymGuide1GeneratorUpAndRunningText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantGymGuide1SomeoneStoleAPartText:
	.string "Someone made off\n"
	.string "with a part that's\p"
	.string "essential for the\n"
	.string "generator.\p"
	.string "Without it, the\n"
	.string "new generator's\l"
	.string "useless!$"

PowerPlantGymGuide1GeneratorUpAndRunningText:
	.string "The generator's up\n"
	.string "and running. It's\p"
	.string "making electricity\n"
	.string "to spare.$"

PowerPlantGymGuide2Script::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, PowerPlantGymGuide2Script_ReturnedMachinePart
	message PowerPlantGymGuide2PowerPlantUpAndRunningText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantGymGuide2Script_ReturnedMachinePart::
	message PowerPlantGymGuide2GeneratorIsRunningAgainText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantGymGuide2PowerPlantUpAndRunningText:
	.string "This POWER PLANT\n"
	.string "had been abandoned\l"
	.string "in the past.\p"
	.string "We got it back up\n"
	.string "and running to\p"
	.string "provide power to\n"
	.string "the MAGNET TRAIN.$"

PowerPlantGymGuide2GeneratorIsRunningAgainText:
	.string "The generator's\n"
	.string "running again!$"

PowerPlantOfficer2Script::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, PowerPlantOfficer2Script_ReturnedMachinePart
	message PowerPlantOfficer2ManagerHasBeenSadAndFuriousText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantOfficer2Script_ReturnedMachinePart::
	message PowerPlantOfficer2ManagerHasBeenCheerfulText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantOfficer2ManagerHasBeenSadAndFuriousText:
	.string "The POWER PLANT's\n"
	.string "MANAGER is up\l"
	.string "ahead.\p"
	.string "But since someone\n"
	.string "wrecked the gener-\l"
	.string "ator, he's been\l"
	.string "both sad and\l"
	.string "furious…$"

PowerPlantOfficer2ManagerHasBeenCheerfulText:
	.string "Since the gener-\n"
	.string "ator's been fixed,\p"
	.string "the MANAGER has\n"
	.string "been cheerful.$"

PowerPlantGymGuide4Script::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, PowerPlantGymGuide4Script_ReturnedMachinePart
	message PowerPlantGymGuide4MagnetTrainConsumesElectricityText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantGymGuide4Script_ReturnedMachinePart::
	message PowerPlantGymGuide4WeCanGetMagnetTrainRunningText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantGymGuide4MagnetTrainConsumesElectricityText:
	.string "The MAGNET TRAIN\n"
	.string "consumes a lot of\l"
	.string "electricity.\p"
	.string "It can't move if\n"
	.string "the new generator\l"
	.string "isn't operating.$"

PowerPlantGymGuide4WeCanGetMagnetTrainRunningText:
	.string "All right! We can\n"
	.string "finally get the\p"
	.string "MAGNET TRAIN\n"
	.string "running again.$"

PowerPlantManager::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, PowerPlantManager_ReturnedMachinePart
	@ TODO: checkitem MACHINE_PART
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_ne PowerPlantManager_FoundMachinePart
	goto_if_set FLAG_MET_MANAGER_AT_POWER_PLANT, PowerPlantManager_MetManager
	message PowerPlantManagerWhoWouldRuinMyGeneratorText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_MET_MANAGER_AT_POWER_PLANT
	clearflag FLAG_CERULEAN_GYM_ROCKET
	clearflag FLAG_FOUND_MACHINE_PART_IN_CERULEAN_GYM
	setvar VAR_SCENE_CERULEAN_GYM, SCENE_CERULEANGYM_GRUNT_RUNS_OUT
	setvar VAR_SCENE_POWER_PLANT, SCENE_POWERPLANT_GUARD_GETS_PHONE_CALL
	releaseall
	end

PowerPlantManager_ReturnedMachinePart::
	goto_if_set FLAG_GOT_TM07_ZAP_CANNON, PowerPlantManager_GotZapCannon
	message PowerPlantManagerTakeThisTMText
	waitmessage
	waitbuttonpress
	@ TODO: verbosegiveitem TM_ZAP_CANNON
	setvar VAR_RESULT, FALSE
	compare VAR_RESULT, FALSE
	goto_if_eq PowerPlantManager_NoRoom
	setflag FLAG_GOT_TM07_ZAP_CANNON
	message PowerPlantManagerTM07IsZapCannonText
	waitmessage
	waitbuttonpress
	goto PowerPlantManager_NoRoom

PowerPlantManager_FoundMachinePart::
	message PowerPlantManagerThatsThePartText
	waitmessage
	waitbuttonpress
	@ TODO: takeitem MACHINE_PART
	setvar VAR_RESULT, FALSE
	setflag FLAG_RETURNED_MACHINE_PART
	clearflag FLAG_SAFFRON_TRAIN_STATION_POPULATION
	setflag FLAG_ROUTE_5_6_POKEFAN_M_BLOCKS_UNDERGROUND_PATH
	setflag FLAG_ROUTE_24_ROCKET
	setflag FLAG_RESTORED_POWER_TO_KANTO
	clearflag FLAG_GOLDENROD_TRAIN_STATION_GENTLEMAN
	goto PowerPlantManager_ReturnedMachinePart

PowerPlantManager_MetManager::
	message PowerPlantManagerIWontForgiveCulpritText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantManagerWhoWouldRuinMyGeneratorText:
	.string "MANAGER: I, I, I'm\n"
	.string "ready to blast\l"
	.string "someone!\p"
	.string "Who would dare\n"
	.string "ruin my generator?\p"
	.string "I spent so much\n"
	.string "time on it!\p"
	.string "If I catch him,\n"
	.string "he's going to get\p"
	.string "a taste of my ZAP\n"
	.string "CANNON!$"

PowerPlantManager_GotZapCannon::
	message PowerPlantManagerMyBelovedGeneratorText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantManagerTakeThisTMText:
	.string "Wahah! Thanks!\p"
	.string "Here! Take this TM\n"
	.string "as a reward!$"

PowerPlantManager_NoRoom::
	closemessage
	releaseall
	end

PowerPlantManagerTM07IsZapCannonText:
	.string "MANAGER: TM07 is\n"
	.string "my ZAP CANNON.\p"
	.string "It's a powerful\n"
	.string "technique!\p"
	.string "It's not what any-\n"
	.string "one would consider\p"
	.string "accurate, but it\n"
	.string "packs a wallop!$"

PowerPlantManagerThatsThePartText:
	.string "MANAGER: Ah! Yeah!\p"
	.string "That's the missing\n"
	.string "PART from my be-\l"
	.string "loved generator!\l"
	.string "You found it?$"

PowerPlantManagerIWontForgiveCulpritText:
	.string "MANAGER: I won't\n"
	.string "forgive him!\p"
	.string "The culprit can\n"
	.string "cry and apologize,\p"
	.string "but I'll still\n"
	.string "hammer him!\p"
	.string "Gahahahah!$"

PowerPlantManagerMyBelovedGeneratorText:
	.string "MANAGER: My be-\n"
	.string "loved generator!\p"
	.string "Keep pumping the\n"
	.string "electricity out!$"

PowerPlant_Forest::
	lock
	faceplayer
	@ TODO: trade NPC_TRADE_FOREST
	waitbuttonpress
	closemessage
	releaseall
	end

PowerPlantGuardPhoneScript::
	lockall
	playse SE_PHONE_CALL
	applymovement 1, Crystal_Movement_EmoteShock
	waitmovement 0
	waitse
	delay 60
	applymovement 1, PowerPlantOfficer1ApproachGymGuide2Movement
	waitmovement 0
	turnobject 2, DIR_SOUTH
	turnobject 3, DIR_SOUTH
	message PowerPlantOfficer1CeruleanShadyCharacterText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject 1, DIR_WEST
	turnobject OBJ_EVENT_ID_PLAYER, DIR_EAST
	message PowerPlantOfficer1CouldIAskForYourCooperationText
	waitmessage
	waitbuttonpress
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	applymovement 1, PowerPlantOfficer1ReturnToPostMovement
	waitmovement 0
	setvar VAR_SCENE_POWER_PLANT, SCENE_POWERPLANT_NOOP
	releaseall
	end

PowerPlantOfficer1ApproachGymGuide2Movement:
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

PowerPlantOfficer1CeruleanShadyCharacterText:
	.string "I just got word\n"
	.string "from CERULEAN.\p"
	.string "It appears that a\n"
	.string "shady character\p"
	.string "has been loitering\n"
	.string "around.$"

PowerPlantOfficer1ReturnToPostMovement:
	walk_down
	walk_down
	walk_left
	walk_left
	face_down
	step_end

PowerPlantBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
