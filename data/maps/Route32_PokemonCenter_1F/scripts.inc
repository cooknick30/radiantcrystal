Route32_PokemonCenter_1F_MapScripts::
	.byte 0


Route32Pokecenter1FCooltrainerFScript::
	msgbox Route32Pokecenter1F_Text_Route32Pokecenter1FCooltrainerFText, MSGBOX_NPC
	return


Route32Pokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

Route32Pokecenter1FFishingGuruScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_OLD_ROD, Route32Pokecenter1FFishingGuruScript_GotOldRod
	message Route32Pokecenter1FFishingGuruText_Question
	waitmessage
	yesnobox 20, 8
	compare VAR_RESULT, FALSE
	goto_if_eq Route32Pokecenter1FFishingGuruScript_Refused
	message Route32Pokecenter1FFishingGuruText_Yes
	waitmessage
	waitbuttonpress
	giveitem ITEM_OLD_ROD, 1
	message Route32Pokecenter1FFishingGuruText_GiveOldRod
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_GOT_OLD_ROD
	releaseall
	end

Route32Pokecenter1FFishingGuruScript_GotOldRod::
	message Route32Pokecenter1FFishingGuruText_After
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end


Route32Pokecenter1FFishingGuruScript_Refused::
	message Route32Pokecenter1FFishingGuruText_No
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
