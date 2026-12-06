VioletCity_House1_MapScripts::
	.byte 0


VioletNicknameSpeechHouseTeacherScript::
	msgbox VioletNicknameSpeechHouse_Text_VioletNicknameSpeechHouseTeacherText, MSGBOX_NPC
	return


VioletNicknameSpeechHouseLassScript::
	msgbox VioletNicknameSpeechHouse_Text_VioletNicknameSpeechHouseLassText, MSGBOX_NPC
	return


VioletNicknameSpeechHouseBirdScript::
	lock
	faceplayer
	message VioletNicknameSpeechHouseBirdText
	waitmessage
	playmoncry SPECIES_PIDGEY, 0
	waitbuttonpress
	closemessage
	releaseall
	end
