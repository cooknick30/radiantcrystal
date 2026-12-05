Route27SandstormHouse_MapScripts::
	.byte 0


Route27SandstormHouse_SandstormHouseWoman::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM37_SANDSTORM, Route27SandstormHouse_SandstormHouseWoman_AlreadyGotItem
	@ TODO: special GetFirstPokemonHappiness
	message Route27SandstormHouse_SandstormHouseWomanText1
	waitmessage
	waitbuttonpress
	goto_if_set FLAG_GOT_TM37_SANDSTORM, Route27SandstormHouse_SandstormHouseWoman_Loyal
	goto Route27SandstormHouse_SandstormHouseWoman_Disloyal

Route27SandstormHouse_SandstormHouseWoman_AlreadyGotItem::
	message Route27SandstormHouse_SandstormHouseSandstormDescription
	waitmessage
	waitbuttonpress
	goto Route27SandstormHouse_SandstormHouseWoman_Done

Route27SandstormHouse_SandstormHouseWomanText1:
	.string "Where are you off\n"
	.string "to with POKéMON?\p"
	.string "POKéMON LEAGUE?\p"
	.string "Are your POKéMON\n"
	.string "loyal enough for\l"
	.string "you to win?\p"
	.string "Let me see…$"

Route27SandstormHouse_SandstormHouseWoman_Loyal::
	message Route27SandstormHouse_SandstormHouseWomanLoyalText
	waitmessage
	waitbuttonpress
	giveitem ITEM_TM37_SANDSTORM, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Route27SandstormHouse_SandstormHouseWoman_Done
	setflag FLAG_GOT_TM37_SANDSTORM
	goto Route27SandstormHouse_SandstormHouseWoman_AlreadyGotItem

Route27SandstormHouse_SandstormHouseWoman_Disloyal::
	message Route27SandstormHouse_SandstormHouseWomanDisloyalText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

Route27SandstormHouse_SandstormHouseSandstormDescription:
	.string "TM37 happens to be\n"
	.string "SANDSTORM.\p"
	.string "It's a move that\n"
	.string "inflicts damage on\l"
	.string "both battlers.\p"
	.string "It's for advanced\n"
	.string "trainers only.\p"
	.string "Use it if you\n"
	.string "dare. Good luck!$"

Route27SandstormHouse_SandstormHouseWoman_Done::
	closemessage
	releaseall
	end

Route27SandstormHouse_SandstormHouseWomanLoyalText:
	.string "Ah! Your POKéMON\n"
	.string "trusts you very\l"
	.string "much.\p"
	.string "It's nice to see a\n"
	.string "good trainer.\p"
	.string "Here. A gift for\n"
	.string "your journey.$"

Route27SandstormHouse_SandstormHouseWomanDisloyalText:
	.string "If it doesn't come\n"
	.string "to trust you some\p"
	.string "more, it could be\n"
	.string "tough going.\p"
	.string "Trust is the tie\n"
	.string "that binds POKéMON\l"
	.string "and trainers.$"

Route27SandstormHouse_SandstormHouseBookshelf::
	lockall
	goto Crystal_Std_MagazineBookshelfScript
