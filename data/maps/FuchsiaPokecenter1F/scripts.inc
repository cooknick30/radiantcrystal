FuchsiaPokecenter1F_MapScripts::
	.byte 0


FuchsiaPokecenter1FCooltrainerMScript::
	msgbox FuchsiaPokecenter1FCooltrainerMScript_Text_0, MSGBOX_NPC
	return


FuchsiaPokecenter1FCooltrainerFScript::
	msgbox FuchsiaPokecenter1FCooltrainerFScript_Text_0, MSGBOX_NPC
	return


FuchsiaPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

FuchsiaPokecenter1FJanineImpersonatorScript::
	lock
	faceplayer
	message FuchsiaPokecenter1FJanineImpersonatorText1
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 4, FuchsiaPokecenter1FJanineImpersonatorSpinMovement
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_JANINE_IMPERSONATOR, SPRITE_JANINE: variable sprites keep their first look for now
	message FuchsiaPokecenter1FJanineImpersonatorText2
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 4, FuchsiaPokecenter1FJanineImpersonatorSpinMovement
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_JANINE_IMPERSONATOR, SPRITE_LASS: variable sprites keep their first look for now
	releaseall
	end

FuchsiaPokecenter1FJanineImpersonatorText1:
	.string "I'm JANINE! Hocus-\n"
	.string "pocus… Poof!$"

FuchsiaPokecenter1FJanineImpersonatorSpinMovement:
	face_down
	face_left
	face_up
	face_right
	face_down
	face_left
	face_up
	face_right
	face_down
	face_left
	face_up
	face_right
	face_down
	step_end

FuchsiaPokecenter1FJanineImpersonatorText2:
	.string "See? I look just\n"
	.string "like her now!$"

FuchsiaPokecenter1FCooltrainerMScript_Text_0:
	.string "Hey! You have a\n"
	.string "brand new kind of\l"
	.string "POKéDEX.\p"
	.string "Did PROF.OAK give\n"
	.string "that to you?$"

FuchsiaPokecenter1FCooltrainerFScript_Text_0:
	.string "I got quite a\n"
	.string "shock at the GYM.\p"
	.string "There were all\n"
	.string "these girls who\l"
	.string "looked identical.$"
