OlivineCafe_MapScripts::
	.byte 0


OlivineCafeFishingGuruScript::
	msgbox OlivineCafe_Text_OlivineCafeFishingGuruText, MSGBOX_NPC
	return


OlivineCafeSailorScript::
	msgbox OlivineCafe_Text_OlivineCafeSailorText, MSGBOX_NPC
	return


OlivineCafeStrengthSailorScript::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HM04_STRENGTH, OlivineCafeStrengthSailorScript_GotStrength
	message OlivineCafeStrengthSailorText
	waitmessage
	waitbuttonpress
	giveitem ITEM_HM04_STRENGTH, 1
	setflag FLAG_GOT_HM04_STRENGTH
	goto OlivineCafeStrengthSailorScript_GotStrength

OlivineCafeStrengthSailorScript_GotStrength::
	message OlivineCafeStrengthSailorText_GotStrength
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end
