Route32_PokemonCenter_1F_MapScripts::
	.byte 0


Route32Pokecenter1FCooltrainerFScript::
	msgbox Route32Pokecenter1FCooltrainerFScript_Text_0, MSGBOX_NPC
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

Route32Pokecenter1FFishingGuruText_Question:
	.string "This is a great\n"
	.string "fishing spot.\p"
	.string "You saw people\n"
	.string "fishing? How\l"
	.string "about you?\p"
	.string "Would you like one\n"
	.string "of my RODS?$"

Route32Pokecenter1FFishingGuruScript_Refused::
	message Route32Pokecenter1FFishingGuruText_No
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route32Pokecenter1FFishingGuruText_Yes:
	.string "Heh, that's good\n"
	.string "to hear.\p"
	.string "Now you're an\n"
	.string "angler too!$"

Route32Pokecenter1FFishingGuruText_GiveOldRod:
	.string "Fishing is great!\p"
	.string "If there's water,\n"
	.string "be it the sea or a\p"
	.string "stream, try out\n"
	.string "your ROD.$"

Route32Pokecenter1FFishingGuruText_After:
	.string "Yo, kid. How are\n"
	.string "they biting?$"

Route32Pokecenter1FFishingGuruText_No:
	.string "Oh. That's rather\n"
	.string "disappointing…$"

Route32Pokecenter1FCooltrainerFScript_Text_0:
	.string "What should I make\n"
	.string "my POKéMON hold?\p"
	.string "Maybe an item that\n"
	.string "increases ATTACK\l"
	.string "power…$"
