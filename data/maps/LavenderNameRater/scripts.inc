LavenderNameRater_MapScripts::
	.byte 0


LavenderNameRater::
	lock
	faceplayer
	call Crystal_EventScript_NameRater
	waitbuttonpress
	closemessage
	releaseall
	end
