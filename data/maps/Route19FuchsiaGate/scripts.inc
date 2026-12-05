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

Route19FuchsiaGateOfficerText:
	.string "CINNABAR's volcano\n"
	.string "erupted.\p"
	.string "It hurled boulders\n"
	.string "that cut off ROUTE\l"
	.string "19 indefinitely.\p"
	.string "I wonder if the\n"
	.string "people of CINNABAR\l"
	.string "are safe…$"

Route19FuchsiaGateOfficerText_RocksCleared:
	.string "No CINNABAR citi-\n"
	.string "zens were injured\p"
	.string "by the eruption.\n"
	.string "That's great!$"
