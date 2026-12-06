GoldenrodCity_DeptStore_5F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodDeptStore5FCheckIfSundayCallback_Callback
	.byte 0


GoldenrodDeptStore5FLassScript::
	msgbox GoldenrodDeptStore5F_Text_GoldenrodDeptStore5FLassText, MSGBOX_NPC
	return


GoldenrodDeptStore5FPokefanMScript::
	msgbox GoldenrodDeptStore5F_Text_GoldenrodDeptStore5FPokefanMText, MSGBOX_NPC
	return


GoldenrodDeptStore5FDirectory::
	msgbox GoldenrodDeptStore5F_Text_GoldenrodDeptStore5FDirectoryText, MSGBOX_SIGN
	return


GoldenrodDeptStore5FCheckIfSundayCallback_Callback::
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 0
	goto_if_eq GoldenrodDeptStore5FCheckIfSundayCallback_yes_Callback
	setflag FLAG_GOLDENROD_DEPT_STORE_5F_HAPPINESS_EVENT_LADY
	end

GoldenrodDeptStore5FCheckIfSundayCallback_yes_Callback::
	clearflag FLAG_GOLDENROD_DEPT_STORE_5F_HAPPINESS_EVENT_LADY
	end

GoldenrodDeptStore5FClerkScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM02_HEADBUTT, GoldenrodDeptStore5FClerkScript_headbutt
	goto_if_set FLAG_GOT_TM08_ROCK_SMASH, GoldenrodDeptStore5FClerkScript_onlyrocksmash
	goto GoldenrodDeptStore5FClerkScript_neither

GoldenrodDeptStore5FClerkScript_headbutt::
	goto_if_set FLAG_GOT_TM08_ROCK_SMASH, GoldenrodDeptStore5FClerkScript_both
	goto GoldenrodDeptStore5FClerkScript_onlyheadbutt

	.align 2
GoldenrodDeptStore5F_MartGoldenrod5F3:
	.2byte ITEM_TM41_THUNDERPUNCH
	.2byte ITEM_TM48_FIRE_PUNCH
	.2byte ITEM_TM33_ICE_PUNCH
	.2byte ITEM_TM08_ROCK_SMASH
	.2byte ITEM_NONE

GoldenrodDeptStore5FClerkScript_onlyrocksmash::
	message gText_HowMayIHelpYou
	waitmessage
	pokemart GoldenrodDeptStore5F_MartGoldenrod5F3
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

	.align 2
GoldenrodDeptStore5F_MartGoldenrod5F1:
	.2byte ITEM_TM41_THUNDERPUNCH
	.2byte ITEM_TM48_FIRE_PUNCH
	.2byte ITEM_TM33_ICE_PUNCH
	.2byte ITEM_NONE

GoldenrodDeptStore5FClerkScript_neither::
	message gText_HowMayIHelpYou
	waitmessage
	pokemart GoldenrodDeptStore5F_MartGoldenrod5F1
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

	.align 2
GoldenrodDeptStore5F_MartGoldenrod5F4:
	.2byte ITEM_TM41_THUNDERPUNCH
	.2byte ITEM_TM48_FIRE_PUNCH
	.2byte ITEM_TM33_ICE_PUNCH
	.2byte ITEM_TM02_HEADBUTT
	.2byte ITEM_TM08_ROCK_SMASH
	.2byte ITEM_NONE

GoldenrodDeptStore5FClerkScript_both::
	message gText_HowMayIHelpYou
	waitmessage
	pokemart GoldenrodDeptStore5F_MartGoldenrod5F4
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

	.align 2
GoldenrodDeptStore5F_MartGoldenrod5F2:
	.2byte ITEM_TM41_THUNDERPUNCH
	.2byte ITEM_TM48_FIRE_PUNCH
	.2byte ITEM_TM33_ICE_PUNCH
	.2byte ITEM_TM02_HEADBUTT
	.2byte ITEM_NONE

GoldenrodDeptStore5FClerkScript_onlyheadbutt::
	message gText_HowMayIHelpYou
	waitmessage
	pokemart GoldenrodDeptStore5F_MartGoldenrod5F2
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

GoldenrodDeptStore5F_Mike::
	lock
	faceplayer
	setvar VAR_0x8008, 0  @ NPC_TRADE_MIKE
	call Crystal_EventScript_NPCTrade
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodDeptStore5F_Carrie::
	lock
	faceplayer
	setvar VAR_RESULT, 2
	compare VAR_RESULT, 2
	goto_if_ne GoldenrodDeptStore5F_Carrie_NotGBC
	message GoldenrodDeptStore5FCarrieMysteryGiftExplanationText
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_SYS_MYSTERY_GIFT_ENABLE
	releaseall
	end

GoldenrodDeptStore5F_Carrie_NotGBC::
	message GoldenrodDeptStore5FCarrieMysteryGiftRequiresGBCText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end



GoldenrodDeptStore5FReceptionistScript::
	lock
	faceplayer
	specialvar VAR_RESULT, Crystal_GetWeekday
	compare VAR_RESULT, 0
	goto_if_ne GoldenrodDeptStore5FReceptionistScript_EventIsOver
	goto_if_set FLAG_ENGINE_GOLDENROD_DEPT_STORE_TM27_RETURN, GoldenrodDeptStore5FReceptionistScript_EventIsOver
	@ TODO: special GetFirstPokemonHappiness
	message GoldenrodDeptStore5FReceptionistOhYourMonDotDotDotText
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_ENGINE_GOLDENROD_DEPT_STORE_TM27_RETURN, GoldenrodDeptStore5FReceptionistScript_VeryHappy
	goto_if_set FLAG_ENGINE_GOLDENROD_DEPT_STORE_TM27_RETURN, GoldenrodDeptStore5FReceptionistScript_SomewhatHappy
	goto GoldenrodDeptStore5FReceptionistScript_NotVeryHappy

GoldenrodDeptStore5FReceptionistScript_EventIsOver::
	message GoldenrodDeptStore5FReceptionistThereAreTMsPerfectForMonText
	waitmessage
	waitbuttonpress
	goto GoldenrodDeptStore5FReceptionistScript_Done


GoldenrodDeptStore5FReceptionistScript_VeryHappy::
	message GoldenrodDeptStore5FReceptionistThisMoveShouldBePerfectText
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM27_RETURN, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodDeptStore5FReceptionistScript_Done
	setflag FLAG_ENGINE_GOLDENROD_DEPT_STORE_TM27_RETURN
	closemessage
	releaseall
	end

GoldenrodDeptStore5FReceptionistScript_SomewhatHappy::
	message GoldenrodDeptStore5FReceptionistItsAdorableText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

GoldenrodDeptStore5FReceptionistScript_NotVeryHappy::
	message GoldenrodDeptStore5FReceptionistItLooksEvilHowAboutThisTMText
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM21_FRUSTRATION, 1
	compare VAR_RESULT, FALSE
	goto_if_eq GoldenrodDeptStore5FReceptionistScript_Done
	setflag FLAG_ENGINE_GOLDENROD_DEPT_STORE_TM27_RETURN
	closemessage
	releaseall
	end


GoldenrodDeptStore5FReceptionistScript_Done::
	closemessage
	releaseall
	end




GoldenrodDeptStore5FElevatorButton::
	lockall
	goto Crystal_Std_ElevatorButtonScript
