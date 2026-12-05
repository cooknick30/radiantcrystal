SaffronPokecenter1F_MapScripts::
	.byte 0


SaffronPokecenter1FYoungsterScript::
	msgbox SaffronPokecenter1FYoungsterScript_Text_0, MSGBOX_NPC
	return


SaffronPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

SaffronPokecenter1FTeacherScript::
	lock
	@ TODO(link): special CheckMobileAdapterStatusSpecial
	compare VAR_RESULT, FALSE
	goto_if_ne SaffronPokecenter1FTeacherScript_mobile
	faceplayer
	message SaffronPokecenter1FTeacherText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronPokecenter1FTeacherScript_mobile::
	faceplayer
	message SaffronPokecenter1FTeacherMobileText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronPokecenter1FTeacherText:
	.string "What are JOHTO's\n"
	.string "POKéMON CENTERS\l"
	.string "like?\p"
	.string "…Oh, I see. So\n"
	.string "they're not much\p"
	.string "different from the\n"
	.string "ones in KANTO.\p"
	.string "I can go to JOHTO\n"
	.string "without worrying,\l"
	.string "then!$"

SaffronPokecenter1FTeacherMobileText:
	.string "What are JOHTO's\n"
	.string "POKéMON CENTERS\l"
	.string "like?\p"
	.string "…Oh, I see.\n"
	.string "So they let you\p"
	.string "link with people\n"
	.string "far away?\p"
	.string "Then I'll get my\n"
	.string "friend in JOHTO to\p"
	.string "catch a MARILL and\n"
	.string "trade it to me!$"

SaffronPokecenter1FFisherScript::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_MACHINE_PART, SaffronPokecenter1FFisherScript_SolvedKantoPowerCrisis
	message SaffronPokecenter1FFisherText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronPokecenter1FFisherScript_SolvedKantoPowerCrisis::
	message SaffronPokecenter1FFisherReturnedMachinePartText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

SaffronPokecenter1FFisherText:
	.string "I just happened to\n"
	.string "come through ROCK\p"
	.string "TUNNEL. There was\n"
	.string "some commotion at\l"
	.string "the POWER PLANT.$"

SaffronPokecenter1FFisherReturnedMachinePartText:
	.string "Caves collapse\n"
	.string "easily.\p"
	.string "Several caves have\n"
	.string "disappeared in the\p"
	.string "past few years,\n"
	.string "like the one out-\l"
	.string "side CERULEAN.\p"
	.string "As a pro HIKER,\n"
	.string "that's common\l"
	.string "knowledge.$"

SaffronPokecenter1FYoungsterScript_Text_0:
	.string "SILPH CO.'s HEAD\n"
	.string "OFFICE and the\p"
	.string "MAGNET TRAIN STA-\n"
	.string "TION--they're the\p"
	.string "places to see in\n"
	.string "SAFFRON.$"
