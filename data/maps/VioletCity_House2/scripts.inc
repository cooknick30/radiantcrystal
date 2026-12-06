VioletCity_House2_MapScripts::
	.byte 0


VioletKylesHousePokefanMScript::
	msgbox VioletKylesHouse_Text_VioletKylesHousePokefanMText, MSGBOX_NPC
	return


VioletKylesHouse_Kyle::
	lock
	faceplayer
	@ TODO: trade NPC_TRADE_KYLE
	waitbuttonpress
	closemessage
	releaseall
	end
