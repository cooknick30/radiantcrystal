CinnabarIsland_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CinnabarIslandFlypointCallback_Callback
	.byte 0


CinnabarIslandPokecenterSign::
	msgbox Crystal_StdText_PokecenterSignText, MSGBOX_SIGN
	return


CinnabarIslandGymSign::
	msgbox CinnabarIsland_Text_CinnabarIslandGymSignText, MSGBOX_SIGN
	return


CinnabarIslandSign::
	msgbox CinnabarIsland_Text_CinnabarIslandSignText, MSGBOX_SIGN
	return


CinnabarIslandFlypointCallback_Callback::
	setflag FLAG_ENGINE_FLYPOINT_CINNABAR
	end

CinnabarIslandBlue::
	lock
	faceplayer
	message CinnabarIslandBlueText
	waitmessage
	waitbuttonpress
	closemessage
	playse SE_WARP_IN
	applymovement 1, CinnabarIslandBlueTeleport
	waitmovement 0
	removeobject 1
	clearflag FLAG_VIRIDIAN_GYM_BLUE
	releaseall
	end


CinnabarIslandBlueTeleport:
	@ teleport_from: spin, then rise out of sight
	face_down
	delay_2
	face_right
	delay_2
	face_up
	delay_2
	face_left
	delay_2
	face_down
	delay_2
	face_right
	delay_2
	face_up
	delay_2
	face_left
	delay_2
	fly_up
	step_end
