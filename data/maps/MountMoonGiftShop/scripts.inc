MountMoonGiftShop_MapScripts::
	.byte 0


MountMoonGiftShopLassScript::
	msgbox MountMoonGiftShopLassScript_Text_0, MSGBOX_NPC
	return


	.align 2
MountMoonGiftShop_MartMtMoon:
	.2byte ITEM_POKE_DOLL
	.2byte ITEM_FRESH_WATER
	.2byte ITEM_SODA_POP
	.2byte ITEM_LEMONADE
	.2byte ITEM_REPEL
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

MountMoonGiftShopLassScript_Text_0:
	.string "When the sun goes\n"
	.string "down, CLEFAIRY\l"
	.string "come out to play.$"
