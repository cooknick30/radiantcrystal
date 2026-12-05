SilverCaveRoom3_MapScripts::
	.byte 0


SilverCaveRoom3_Red::
	lock
	fadeoutbgm 0
	faceplayer
	message SilverCaveRoom3_RedSeenText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_wintext TRAINER_RED_RED1, 0, SilverCaveRoom3_RedWinLossText, SilverCaveRoom3_RedWinLossText
	fadeoutbgm 0
	message SilverCaveRoom3_RedLeavesText
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject 1
	delay 30
	fadescreen FADE_FROM_BLACK
	delay 60
	special HealPlayerParty
	@ TODO: credits
	releaseall
	end

SilverCaveRoom3_RedSeenText:
	.string "……\n"
	.string "……$"

SilverCaveRoom3_RedWinLossText:
	.string "…$"

SilverCaveRoom3_RedLeavesText:
	.string "……\n"
	.string "……$"
