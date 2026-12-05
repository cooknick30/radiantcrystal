VioletCity_House1_MapScripts::
	.byte 0


VioletNicknameSpeechHouseTeacherScript::
	msgbox VioletNicknameSpeechHouseTeacherScript_Text_0, MSGBOX_NPC
	return


VioletNicknameSpeechHouseLassScript::
	msgbox VioletNicknameSpeechHouseLassScript_Text_0, MSGBOX_NPC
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

VioletNicknameSpeechHouseBirdText:
	.string "STRAWBERRY: Pijji!$"

VioletNicknameSpeechHouseTeacherScript_Text_0:
	.string "She uses the names\n"
	.string "of her favorite\l"
	.string "things to eat.\p"
	.string "For the nicknames\n"
	.string "she gives to her\l"
	.string "POKéMON, I mean.$"

VioletNicknameSpeechHouseLassScript_Text_0:
	.string "I call my PIDGEY\n"
	.string "STRAWBERRY!$"
