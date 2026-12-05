Route7SaffronGate_MapScripts::
	.byte 0


Route7SaffronGate_Route7SaffronGuardScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, Route7SaffronGate_Route7SaffronGuardScript_ReturnedPart
	message Route7SaffronGate_Route7SaffronGuardPowerPlantText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route7SaffronGate_Route7SaffronGuardScript_ReturnedPart::
	message Route7SaffronGate_Route7SaffronGuardSeriousText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route7SaffronGate_Route7SaffronGuardPowerPlantText:
	.string "Did you hear about\n"
	.string "the accident at\l"
	.string "the POWER PLANT?\p"
	.string "It's located in\n"
	.string "the East, close to\l"
	.string "LAVENDER TOWN.$"

Route7SaffronGate_Route7SaffronGuardSeriousText:
	.string "I take my GUARD\n"
	.string "job seriously.\p"
	.string "Hey! You have a\n"
	.string "POKéDEX.\p"
	.string "OK. You can go\n"
	.string "through.$"
