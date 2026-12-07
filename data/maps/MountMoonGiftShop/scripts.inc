MountMoonGiftShop_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MountMoonGiftShop_TimeOfDayObjects_Callback
	.byte 0


MountMoonGiftShopLassScript::
	msgbox MountMoonGiftShop_Text_MountMoonGiftShopLassText, MSGBOX_NPC
	return


	.align 2
MountMoonGiftShop_MartMtMoon:
	.2byte ITEM_POKE_DOLL
	.2byte ITEM_FRESH_WATER
	.2byte ITEM_SODA_POP
	.2byte ITEM_LEMONADE
	.2byte ITEM_REPEL
	.2byte ITEM_PORTRAITMAIL
	.2byte ITEM_NONE

MountMoonGiftShopClerkScript::
	lock
	faceplayer
	message gText_HowMayIHelpYou
	waitmessage
	pokemart MountMoonGiftShop_MartMtMoon
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

MountMoonGiftShop_TimeOfDayObjects::
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	setflag FLAG_TEMP_5
	setflag FLAG_TEMP_6
	specialvar VAR_RESULT, Crystal_GetTimeOfDay
	compare VAR_RESULT, TIME_MORNING
	goto_if_eq MountMoonGiftShop_TimeOfDayObjects_M
	compare VAR_RESULT, TIME_DAY
	goto_if_eq MountMoonGiftShop_TimeOfDayObjects_D
	return
MountMoonGiftShop_TimeOfDayObjects_M:
	clearflag FLAG_TEMP_3
	clearflag FLAG_TEMP_5
	return
MountMoonGiftShop_TimeOfDayObjects_D:
	clearflag FLAG_TEMP_4
	clearflag FLAG_TEMP_6
	return

MountMoonGiftShop_TimeOfDayObjects_Callback::
	call MountMoonGiftShop_TimeOfDayObjects
	end
