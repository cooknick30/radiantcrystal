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


CianwoodPhotoStudioFishingGuruScript_Refused::
	message CianwoodPhotoStudioFishingGuruText_No
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
