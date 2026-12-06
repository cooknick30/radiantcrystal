SaffronPokecenter1F_MapScripts::
	.byte 0


SaffronPokecenter1FYoungsterScript::
	msgbox SaffronPokecenter1F_Text_SaffronPokecenter1FYoungsterText, MSGBOX_NPC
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
