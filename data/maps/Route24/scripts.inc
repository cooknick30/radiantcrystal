Route24_MapScripts::
	.byte 0


Route24RocketScript::
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	message Route24RocketSeenText
	waitmessage
	waitbuttonpress
	closemessage
	trainerbattle_no_intro TRAINER_GRUNT_M_31, Route24RocketBeatenText
	playbgm MUS_ENCOUNTER_ROCKET, FALSE
	message Route24RocketAfterBattleText
	waitmessage
	waitbuttonpress
	fadeoutbgm 0
	message Route24RocketDisappearsText
	waitmessage
	waitbuttonpress
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject 1
	delay 50
	fadescreen FADE_FROM_BLACK
	fadedefaultbgm
	releaseall
	end
