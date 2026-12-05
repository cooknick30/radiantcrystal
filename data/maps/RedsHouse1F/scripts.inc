RedsHouse1F_MapScripts::
	.byte 0


RedsHouse1FTV::
	msgbox RedsHouse1FTV_Text_0, MSGBOX_SIGN
	return


RedsHouse1F_RedsMom::
	lock
	faceplayer
	goto_if_set FLAG_MET_REDS_MOM, RedsHouse1F_RedsMom_MetAlready
	message RedsHouse1F_RedsMomText1
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_MET_REDS_MOM
	releaseall
	end

RedsHouse1F_RedsMom_MetAlready::
	message RedsHouse1F_RedsMomText2
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

RedsHouse1F_RedsMomText1:
	.string "Hi!\p"
	.string "RED's been away\n"
	.string "for a long time.\p"
	.string "He hasn't called\n"
	.string "either, so I have\p"
	.string "no idea where he\n"
	.string "is or what he's\l"
	.string "been doing.\p"
	.string "They say that no\n"
	.string "word is proof that\p"
	.string "he's doing fine,\n"
	.string "but I do worry\l"
	.string "about him.$"

RedsHouse1F_RedsMomText2:
	.string "I worry about RED\n"
	.string "getting hurt or\p"
	.string "sick, but he's a\n"
	.string "boy. I'm proud\p"
	.string "that he is doing\n"
	.string "what he wants to\p"
	.string "do.$"

RedsHouse1FBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript

RedsHouse1FTV_Text_0:
	.string "They have programs\n"
	.string "that aren't shown\l"
	.string "in JOHTO…$"
