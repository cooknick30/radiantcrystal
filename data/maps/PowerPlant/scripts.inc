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



PowerPlantManager::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, PowerPlantManager_ReturnedMachinePart
	checkitem ITEM_MACHINE_PART, 1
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
	giveitem ITEM_TM07_ZAP_CANNON, 1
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
	removeitem ITEM_MACHINE_PART, 1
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


PowerPlantManager_GotZapCannon::
	message PowerPlantManagerMyBelovedGeneratorText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


PowerPlantManager_NoRoom::
	closemessage
	releaseall
	end





PowerPlant_Forest::
	lock
	faceplayer
	setvar VAR_0x8008, 6  @ NPC_TRADE_FOREST
	call Crystal_EventScript_NPCTrade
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
