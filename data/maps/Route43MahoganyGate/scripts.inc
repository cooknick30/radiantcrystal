Route43MahoganyGate_MapScripts::
	.byte 0


Route43MahoganyGateOfficer::
	lock
	faceplayer
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, Route43MahoganyGateOfficer_RocketsCleared
	message Route43MahoganyGateOfficerText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route43MahoganyGateOfficer_RocketsCleared::
	message Route43MahoganyGateOfficerRocketsClearedText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
