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

Route6SaffronGate_Route6SaffronGuardWelcomeText:
	.string "Welcome to SAFFRON\n"
	.string "CITY, home of the\l"
	.string "MAGNET TRAIN!\p"
	.string "…That's what I'd\n"
	.string "normally say, but\p"
	.string "the MAGNET TRAIN\n"
	.string "isn't running now.\p"
	.string "It's not getting\n"
	.string "any electricity\p"
	.string "because there's\n"
	.string "something wrong\p"
	.string "with the POWER\n"
	.string "PLANT.$"

Route6SaffronGate_Route6SaffronGuardMagnetTrainText:
	.string "The MAGNET TRAIN\n"
	.string "is the most famous\p"
	.string "thing about SAF-\n"
	.string "FRON.$"
