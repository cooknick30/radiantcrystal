RedsHouse1F_MapScripts::
	.byte 0


RedsHouse1FTV::
	msgbox RedsHouse1F_Text_RedsHouse1FTVText, MSGBOX_SIGN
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



RedsHouse1FBookshelf::
	lockall
	goto Crystal_Std_PictureBookshelfScript
