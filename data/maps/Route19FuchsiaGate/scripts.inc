Route19FuchsiaGate_MapScripts::
	.byte 0


Route19FuchsiaGateOfficerScript::
	lock
	faceplayer
	goto_if_set FLAG_CINNABAR_ROCKS_CLEARED, Route19FuchsiaGateOfficerScript_RocksCleared
	message Route19FuchsiaGateOfficerText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route19FuchsiaGateOfficerScript_RocksCleared::
	message Route19FuchsiaGateOfficerText_RocksCleared
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
