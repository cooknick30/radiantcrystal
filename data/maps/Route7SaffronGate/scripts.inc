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
