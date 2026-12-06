Route6SaffronGate_MapScripts::
	.byte 0


Route6SaffronGate_Route6SaffronGuardScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, Route6SaffronGate_Route6SaffronGuardScript_ReturnedPart
	message Route6SaffronGate_Route6SaffronGuardWelcomeText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route6SaffronGate_Route6SaffronGuardScript_ReturnedPart::
	message Route6SaffronGate_Route6SaffronGuardMagnetTrainText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
