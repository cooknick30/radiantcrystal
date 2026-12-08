FuchsiaPokecenter1F_MapScripts::
	.byte 0


FuchsiaPokecenter1FCooltrainerMScript::
	msgbox FuchsiaPokecenter1F_Text_FuchsiaPokecenter1FCooltrainerMText, MSGBOX_NPC
	return


FuchsiaPokecenter1FCooltrainerFScript::
	msgbox FuchsiaPokecenter1F_Text_FuchsiaPokecenter1FCooltrainerFText, MSGBOX_NPC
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
	@ variablesprite SPRITE_JANINE_IMPERSONATOR, SPRITE_JANINE: this variable sprite keeps its first look for now
	special Crystal_LoadUsedSpritesGFX
	message FuchsiaPokecenter1FJanineImpersonatorText2
	waitmessage
	waitbuttonpress
	closemessage
	applymovement 4, FuchsiaPokecenter1FJanineImpersonatorSpinMovement
	waitmovement 0
	faceplayer
	@ variablesprite SPRITE_JANINE_IMPERSONATOR, SPRITE_LASS: this variable sprite keeps its first look for now
	special Crystal_LoadUsedSpritesGFX
	releaseall
	end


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
