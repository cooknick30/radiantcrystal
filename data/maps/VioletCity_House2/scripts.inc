VioletCity_House2_MapScripts::
	.byte 0


VioletKylesHousePokefanMScript::
	msgbox VioletKylesHousePokefanMScript_Text_0, MSGBOX_NPC
	return


VioletKylesHouse_Kyle::
	lock
	faceplayer
	@ TODO: trade NPC_TRADE_KYLE
	waitbuttonpress
	closemessage
	releaseall
	end

VioletKylesHousePokefanMScript_Text_0:
	.string "A POKéMON you get\n"
	.string "in a trade grows\l"
	.string "quickly.\p"
	.string "But if you don't\n"
	.string "have the right GYM\p"
	.string "BADGE, they may\n"
	.string "disobey you.$"
