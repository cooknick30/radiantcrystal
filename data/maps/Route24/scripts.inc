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

Route24RocketSeenText:
	.string "Hey, kid! Me am a\n"
	.string "TEAM ROCKET member\l"
	.string "kind of guy!\p"
	.string "Come from another\n"
	.string "country, a trainer\l"
	.string "number one, me!\p"
	.string "Think I did, if\n"
	.string "stop the energy,\p"
	.string "be big panic for\n"
	.string "here people!\p"
	.string "Secret it is my\n"
	.string "mission, so tell\l"
	.string "you I not!\p"
	.string "But! If win you do\n"
	.string "versus me, a man I\p"
	.string "be and mine secret\n"
	.string "to you I tell.\p"
	.string "Hey, kid! Battle\n"
	.string "begin we do!$"

Route24RocketBeatenText:
	.string "Ayieeeh! No, no,\n"
	.string "no, believe it I\l"
	.string "can't!\p"
	.string "Strong very much\n"
	.string "be you! Match I am\l"
	.string "not to you!$"

Route24RocketAfterBattleText:
	.string "OK. Tell you mine\n"
	.string "secret will I.\p"
	.string "MACHINE PART steal\n"
	.string "by me, hide it I\p"
	.string "did in GYM of the\n"
	.string "CERULEAN.\p"
	.string "Inside water put\n"
	.string "it I did. Look for\p"
	.string "in water center of\n"
	.string "GYM at.\p"
	.string "But you forget me\n"
	.string "not!\p"
	.string "Beat you for sure\n"
	.string "will TEAM ROCKET.\p"
	.string "Come from JOHTO\n"
	.string "will they, mine\p"
	.string "friends, yes. Will\n"
	.string "revenge they are.$"

Route24RocketDisappearsText:
	.string "…\p"
	.string "You say what? TEAM\n"
	.string "ROCKET bye-bye a\p"
	.string "go-go? Broken it\n"
	.string "is says you?\p"
	.string "Oh, no! Should I\n"
	.string "do what now on\l"
	.string "from, me?$"
