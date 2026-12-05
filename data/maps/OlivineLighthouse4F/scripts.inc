OlivineLighthouse4F_MapScripts::
	.byte 0


OlivineLighthouse4F_TrainerSailorKent::
	trainerbattle_single TRAINER_SAILOR_KENT, OlivineLighthouse4F_SailorKentSeenText, OlivineLighthouse4F_SailorKentBeatenText
	goto OlivineLighthouse4F_TrainerSailorKent_Script

OlivineLighthouse4F_SailorKentSeenText:
	.string "JASMINE must be\n"
	.string "worried sick about\l"
	.string "the POKéMON here.\p"
	.string "She won't even\n"
	.string "smile these days.$"

OlivineLighthouse4F_SailorKentBeatenText:
	.string "I can't manage a\n"
	.string "smile either…$"

OlivineLighthouse4F_TrainerSailorKent_Script::
	message OlivineLighthouse4F_SailorKentAfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineLighthouse4F_SailorKentAfterBattleText:
	.string "Speaking of sick,\n"
	.string "I've heard there's\p"
	.string "a good PHARMACY in\n"
	.string "CIANWOOD.$"

OlivineLighthouse4F_TrainerLassConnie::
	trainerbattle_single TRAINER_LASS_CONNIE_1, OlivineLighthouse4F_LassConnie1SeenText, OlivineLighthouse4F_LassConnie1BeatenText
	goto OlivineLighthouse4F_TrainerLassConnie_Script

OlivineLighthouse4F_LassConnie1SeenText:
	.string "JASMINE is this\n"
	.string "city's GYM LEADER.\p"
	.string "I mean to bring\n"
	.string "her back with me.\p"
	.string "Nobody had better\n"
	.string "get in my way!$"

OlivineLighthouse4F_LassConnie1BeatenText:
	.string "Aaack! My POKéMON!$"

OlivineLighthouse4F_TrainerLassConnie_Script::
	message OlivineLighthouse4F_LassConnie1AfterBattleText
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

OlivineLighthouse4F_LassConnie1AfterBattleText:
	.string "Right. Anybody\n"
	.string "would be worried\l"
	.string "if his or her own\l"
	.string "POKéMON were hurt.\p"
	.string "I'll pray for the\n"
	.string "POKéMON here, so\p"
	.string "JASMINE can come\n"
	.string "back to the GYM.$"
