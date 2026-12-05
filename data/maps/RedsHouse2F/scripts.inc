RedsHouse2F_MapScripts::
	.byte 0


RedsHouse2FN64Script::
	msgbox RedsHouse2FN64Script_Text_0, MSGBOX_SIGN
	return


RedsHouse2FPCScript::
	msgbox RedsHouse2FPCScript_Text_0, MSGBOX_SIGN
	return


RedsHouse2FN64Script_Text_0:
	.string "{PLAYER} played the\n"
	.string "N64.\p"
	.string "Better get going--\n"
	.string "no time to lose!$"

RedsHouse2FPCScript_Text_0:
	.string "It looks like it\n"
	.string "hasn't been used\l"
	.string "in a long time…$"
