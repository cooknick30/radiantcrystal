CianwoodPhotoStudio_MapScripts::
	.byte 0


CianwoodPhotoStudioFishingGuruScript::
	lock
	faceplayer
	message CianwoodPhotoStudioFishingGuruText_Question
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq CianwoodPhotoStudioFishingGuruScript_Refused
	message CianwoodPhotoStudioFishingGuruText_Yes
	waitmessage
	waitbuttonpress
	@ TODO: special PhotoStudio
	waitbuttonpress
	closemessage
	releaseall
	end

CianwoodPhotoStudioFishingGuruText_Question:
	.string "You have magnifi-\n"
	.string "cent POKéMON with\l"
	.string "you.\p"
	.string "How about a photo\n"
	.string "for a souvenir?$"

CianwoodPhotoStudioFishingGuruScript_Refused::
	message CianwoodPhotoStudioFishingGuruText_No
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

CianwoodPhotoStudioFishingGuruText_Yes:
	.string "OK! Big smile now!$"

CianwoodPhotoStudioFishingGuruText_No:
	.string "Oh, that's too\n"
	.string "bad. I thought it\p"
	.string "would be a great\n"
	.string "memento…$"
