@ The engine's own scripts for this map before it was reconverted from
@ pokecrystal. Kept because engine code and shared scripts call them.

Route34_LegacyMapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route34_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route34_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION:
	special CrystalDaycareRefreshYard
	goto_if_set FLAG_PENDING_DAYCARE_EGG, Route34_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION_1
	setflag FLAG_HIDE_ROUTE_34_DAYCARE_MAN_OUTSIDE
	return

Route34_LegacyMapScripts_MAP_SCRIPT_ON_TRANSITION_1:
	clearflag FLAG_HIDE_ROUTE_34_DAYCARE_MAN_OUTSIDE
	return


Route34_EventScript_Todd::
	trainerbattle_single TRAINER_TODD, Route34_Text_ToddIntro, Route34_Text_ToddDefeated
	setvar VAR_0x8008, 5
	call CrystalPhoneNpcScript
	release
	return


Route34_EventScript_Samuel::
	trainerbattle_single TRAINER_SAMUEL, Route34_Text_SamuelIntro, Route34_Text_SamuelDefeated
	msgbox Route34_Text_SamuelPostBattle, MSGBOX_AUTOCLOSE
	return


Route34_EventScript_Ian::
	trainerbattle_single TRAINER_IAN, Route34_Text_IanIntro, Route34_Text_IanDefeated
	msgbox Route34_Text_IanPostBattle, MSGBOX_AUTOCLOSE
	return


Route34_EventScript_Gina::
	trainerbattle_single TRAINER_GINA, Route34_Text_GinaIntro, Route34_Text_GinaDefeated
	setvar VAR_0x8008, 6
	call CrystalPhoneNpcScript
	release
	return


Route34_EventScript_Keith::
	lock
	faceplayer
	gettime
	compare VAR_0x8002, TIME_NIGHT
	goto_if_eq Route34_EventScript_Keith_2
	msgbox Route34_EventScript_Keith_Text_0
Route34_EventScript_Keith_1:
	release
	return

Route34_EventScript_Keith_2:
	trainerbattle_single TRAINER_KEITH, Route34_Text_KeithIntro, Route34_Text_KeithDefeated
	msgbox Route34_Text_KeithPostBattle
	goto Route34_EventScript_Keith_1


Route34_EventScript_Brandon::
	trainerbattle_single TRAINER_BRANDON, Route34_Text_BrandonIntro, Route34_Text_BrandonDefeated
	msgbox Route34_Text_BrandonPostBattle, MSGBOX_AUTOCLOSE
	return


Route34_EventScript_Irene::
	trainerbattle_single TRAINER_IRENE, Route34_Text_IreneIntro, Route34_Text_IreneDefeated
	checktrainerflag TRAINER_KATE
	goto_if 0, Route34_EventScript_Irene_2
	msgbox Route34_Text_IrenePostBattle
Route34_EventScript_Irene_1:
	release
	return

Route34_EventScript_Irene_2:
	msgbox Route34_EventScript_Irene_Text_0
	goto Route34_EventScript_Irene_1


Route34_EventScript_Jenn::
	trainerbattle_single TRAINER_JENN, Route34_Text_JennIntro, Route34_Text_JennDefeated
	checktrainerflag TRAINER_KATE
	goto_if 0, Route34_EventScript_Jenn_2
	msgbox Route34_Text_JennPostBattle
Route34_EventScript_Jenn_1:
	release
	return

Route34_EventScript_Jenn_2:
	msgbox Route34_EventScript_Jenn_Text_0
	goto Route34_EventScript_Jenn_1


Route34_EventScript_Kate::
	trainerbattle_single TRAINER_KATE, Route34_Text_KateIntro, Route34_Text_KateDefeated
	goto_if_unset FLAG_RECEIVED_SOFT_SAND_FROM_KATE, Route34_EventScript_Kate_2
Route34_EventScript_Kate_1:
	msgbox Route34_Text_KatePostBattle, MSGBOX_AUTOCLOSE
	return

Route34_EventScript_Kate_2:
	msgbox Route34_EventScript_Kate_Text_0
	giveitem ITEM_SOFT_SAND
	compare VAR_RESULT, 0
	goto_if_eq Route34_EventScript_Kate_5
Route34_EventScript_Kate_4:
	setflag FLAG_RECEIVED_SOFT_SAND_FROM_KATE
	goto Route34_EventScript_Kate_1

Route34_EventScript_Kate_5:
	goto Common_EventScript_ShowBagIsFull
	goto Route34_EventScript_Kate_4


Route34_EventScript_DirectionsSign::
	msgbox Route34_EventScript_DirectionsSign_Text_0, MSGBOX_SIGN
	return


Route34_EventScript_TrainerTipsSign::
	msgbox Route34_EventScript_TrainerTipsSign_Text_0, MSGBOX_SIGN
	return


Route34_EventScript_DaycareSign::
	msgbox Route34_EventScript_DaycareSign_Text_0, MSGBOX_SIGN
	return


Route34_EventScript_CrystalDaycareMon1::
	lock
	setvar VAR_0x8006, 0
	goto Route34_EventScript_CrystalDaycareMonCommon
	return


Route34_EventScript_CrystalDaycareMon2::
	lock
	setvar VAR_0x8006, 1
	goto Route34_EventScript_CrystalDaycareMonCommon
	return


Route34_EventScript_CrystalDaycareMonCommon::
	specialvar VAR_0x8008, CrystalDaycarePrepareYardTalk
	compare VAR_0x8008, SPECIES_NONE
	goto_if_ne Route34_EventScript_CrystalDaycareMonCommon_2
Route34_EventScript_CrystalDaycareMonCommon_1:
	release
	return

Route34_EventScript_CrystalDaycareMonCommon_2:
	compare VAR_0x8006, 0
	goto_if_eq Route34_EventScript_CrystalDaycareMonCommon_5
	msgbox CrystalDaycare_Text_LeftWithDayCareLadyText, MSGBOX_DEFAULT
Route34_EventScript_CrystalDaycareMonCommon_4:
	playmoncry VAR_0x8008, 0
	waitmoncry
	specialvar VAR_RESULT, CrystalDaycarePrepareYardCompatibility
	switch VAR_RESULT
	case 0, Route34_EventScript_CrystalDaycareMonCommon_9
	case 1, Route34_EventScript_CrystalDaycareMonCommon_10
	case 2, Route34_EventScript_CrystalDaycareMonCommon_11
	case 3, Route34_EventScript_CrystalDaycareMonCommon_12
	case 4, Route34_EventScript_CrystalDaycareMonCommon_13
	goto Route34_EventScript_CrystalDaycareMonCommon_1

Route34_EventScript_CrystalDaycareMonCommon_5:
	msgbox CrystalDaycare_Text_LeftWithDayCareManText, MSGBOX_DEFAULT
	goto Route34_EventScript_CrystalDaycareMonCommon_4

Route34_EventScript_CrystalDaycareMonCommon_9:
	msgbox CrystalDaycare_Text_BreedBrimmingWithEnergyText, MSGBOX_DEFAULT
	goto Route34_EventScript_CrystalDaycareMonCommon_1

Route34_EventScript_CrystalDaycareMonCommon_10:
	msgbox CrystalDaycare_Text_BreedNoInterestText, MSGBOX_DEFAULT
	goto Route34_EventScript_CrystalDaycareMonCommon_1

Route34_EventScript_CrystalDaycareMonCommon_11:
	msgbox CrystalDaycare_Text_BreedAppearsToCareForText, MSGBOX_DEFAULT
	goto Route34_EventScript_CrystalDaycareMonCommon_1

Route34_EventScript_CrystalDaycareMonCommon_12:
	msgbox CrystalDaycare_Text_BreedFriendlyText, MSGBOX_DEFAULT
	goto Route34_EventScript_CrystalDaycareMonCommon_1

Route34_EventScript_CrystalDaycareMonCommon_13:
	msgbox CrystalDaycare_Text_BreedShowsInterestText, MSGBOX_DEFAULT
	goto Route34_EventScript_CrystalDaycareMonCommon_1


Route34_EventScript_LegacyDecorationDormant::
	end


Route34_EventScript_Keith_Text_0:
	.string "I'm on patrol for suspicious\n"
	.string "individuals.$"

Route34_EventScript_Irene_Text_0:
	.string "IRENE: My sister KATE will get\n"
	.string "you for this!$"

Route34_EventScript_Jenn_Text_0:
	.string "JENN: Don't get cocky!\n"
	.string "My sister KATE is tough!$"

Route34_EventScript_Kate_Text_0:
	.string "KATE: You're too strong.\n"
	.string "I didn't stand a chance.\p"
	.string "Here.\n"
	.string "You deserve this.$"

Route34_EventScript_DirectionsSign_Text_0:
	.string "ROUTE 34\n"
	.string "GOLDENROD CITY - AZALEA TOWN\p"
	.string "ILEX FOREST SOMEWHERE BETWEEN$"

Route34_EventScript_TrainerTipsSign_Text_0:
	.string "TRAINER TIPS\p"
	.string "BERRY trees grow new BERRIES\n"
	.string "every day.\p"
	.string "Make a note of which trees bear\n"
	.string "which BERRIES.$"

Route34_EventScript_DaycareSign_Text_0:
	.string "DAY-CARE\n"
	.string "LET US RAISE YOUR POKéMON FOR YOU!$"
