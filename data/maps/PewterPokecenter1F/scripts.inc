PewterPokecenter1F_MapScripts::
	.byte 0


PewterPokecenter1FTeacherScript::
	msgbox PewterPokecenter1F_Text_PewterPokecenter1FTeacherText, MSGBOX_NPC
	return


PewterPokecenter1FBugCatcherScript::
	msgbox PewterPokecenter1F_Text_PewterPokecenter1FBugCatcherText, MSGBOX_NPC
	return


PewterPokecenter1FNurseScript::
	lock
	goto Crystal_Std_PokecenterNurseScript

PewterPokecenter1F_PewterJigglypuff::
	lock
	message PewterPokecenter1F_PewterJigglypuffText
	waitmessage
	playmoncry SPECIES_JIGGLYPUFF, 0
	waitbuttonpress
	closemessage
	releaseall
	end


PewterPokecenter1F_Chris::
	lock
	faceplayer
	setvar VAR_0x8008, 4  @ NPC_TRADE_CHRIS
	call Crystal_EventScript_NPCTrade
	waitbuttonpress
	closemessage
	releaseall
	end
