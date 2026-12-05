LakeOfRageMagikarpHouse_MapScripts::
	.byte 0


LakeOfRageMagikarpHouse_MagikarpLengthRaterScript::
	lock
	faceplayer
	goto_if_set FLAG_LAKE_OF_RAGE_ELIXIR_ON_STANDBY, LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_GetReward
	goto_if_set FLAG_LAKE_OF_RAGE_ASKED_FOR_MAGIKARP, LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_AskedForMagikarp
	goto_if_set FLAG_CLEARED_ROCKET_HIDEOUT, LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_ClearedRocketHideout
	goto_if_set FLAG_LAKE_OF_RAGE_EXPLAINED_WEIRD_MAGIKARP, LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_ExplainedHistory
	message LakeOfRageMagikarpHouse_MagikarpLengthRaterText_LakeOfRageHistory
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_LAKE_OF_RAGE_EXPLAINED_WEIRD_MAGIKARP
	releaseall
	end

LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_GetReward::
	message LakeOfRageMagikarpHouse_MagikarpLengthRaterText_Memento
	waitmessage
	waitbuttonpress
	giveitem ITEM_ELIXIR, 1
	compare VAR_RESULT, FALSE
	goto_if_eq LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_NoRoom
	message LakeOfRageMagikarpHouse_MagikarpLengthRaterText_Bonus
	waitmessage
	waitbuttonpress
	closemessage
	clearflag FLAG_LAKE_OF_RAGE_ELIXIR_ON_STANDBY
	releaseall
	end

LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_AskedForMagikarp::
	setvar VAR_RESULT, 129
	@ TODO: special FindPartyMonThatSpecies
	compare VAR_RESULT, FALSE
	goto_if_eq LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_ClearedRocketHideout
	message LakeOfRageMagikarpHouse_MagikarpLengthRaterText_YouHaveAMagikarp
	waitmessage
	waitbuttonpress
	@ TODO: special CheckMagikarpLength
	compare VAR_RESULT, 0
	goto_if_eq LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_NotMagikarp
	compare VAR_RESULT, 1
	goto_if_eq LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_Refused
	compare VAR_RESULT, 2
	goto_if_eq LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_TooShort
	goto LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_GetReward

LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_ClearedRocketHideout::
	message LakeOfRageMagikarpHouse_MagikarpLengthRaterText_WorldsLargestMagikarp
	waitmessage
	waitbuttonpress
	closemessage
	setflag FLAG_LAKE_OF_RAGE_ASKED_FOR_MAGIKARP
	releaseall
	end

LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_ExplainedHistory::
	message LakeOfRageMagikarpHouse_MagikarpLengthRaterText_MenInBlack
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRageMagikarpHouse_MagikarpLengthRaterText_LakeOfRageHistory:
	.string "LAKE OF RAGE is\n"
	.string "actually a crater\p"
	.string "made by rampaging\n"
	.string "GYARADOS.\p"
	.string "The crater filled\n"
	.string "up with rainwater\p"
	.string "and the LAKE was\n"
	.string "formed.\p"
	.string "That's the story\n"
	.string "passed on from my\p"
	.string "Grandpa's great-\n"
	.string "great-grandpa.\p"
	.string "It used to be that\n"
	.string "you could catch\p"
	.string "lively MAGIKARP\n"
	.string "there, but…\p"
	.string "I don't understand\n"
	.string "what's happening.$"

LakeOfRageMagikarpHouse_MagikarpLengthRaterText_Memento:
	.string "Wow! This one is\n"
	.string "outstanding!\p"
	.string "I tip my hat to\n"
	.string "you!\p"
	.string "Take this as a\n"
	.string "memento!$"

LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_NoRoom::
	closemessage
	setflag FLAG_LAKE_OF_RAGE_ELIXIR_ON_STANDBY
	releaseall
	end

LakeOfRageMagikarpHouse_MagikarpLengthRaterText_Bonus:
	.string "The record is the\n"
	.string "important thing.\p"
	.string "Think of that as\n"
	.string "a bonus!$"

LakeOfRageMagikarpHouse_MagikarpLengthRaterText_YouHaveAMagikarp:
	.string "Ah, you have a\n"
	.string "MAGIKARP! Let's\p"
	.string "see how big that\n"
	.string "baby is.$"

LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_NotMagikarp::
	message LakeOfRageMagikarpHouse_MagikarpLengthRaterText_NotMagikarp
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_Refused::
	message LakeOfRageMagikarpHouse_MagikarpLengthRaterText_Refused
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRageMagikarpHouse_MagikarpLengthRaterScript_TooShort::
	message LakeOfRageMagikarpHouse_MagikarpLengthRaterText_TooShort
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

LakeOfRageMagikarpHouse_MagikarpLengthRaterText_WorldsLargestMagikarp:
	.string "LAKE OF RAGE is\n"
	.string "back to normal.\p"
	.string "The MAGIKARP have\n"
	.string "returned.\p"
	.string "I may yet realize\n"
	.string "my dream of see-\l"
	.string "ing the world's\l"
	.string "largest MAGIKARP.\p"
	.string "Do you have a ROD?\n"
	.string "Please help me if\l"
	.string "you do.$"

LakeOfRageMagikarpHouse_MagikarpLengthRaterText_MenInBlack:
	.string "The LAKE hasn't\n"
	.string "been normal since\p"
	.string "those men wearing\n"
	.string "black arrived.$"

LakeOfRageMagikarpHouse_MagikarpLengthRaterText_NotMagikarp:
	.string "What? That's not a\n"
	.string "MAGIKARP!$"

LakeOfRageMagikarpHouse_MagikarpLengthRaterText_Refused:
	.string "Oh… So you didn't\n"
	.string "get one good\p"
	.string "enough to show me?\n"
	.string "Maybe next time.$"

LakeOfRageMagikarpHouse_MagikarpLengthRaterText_TooShort:
	.string "Wow! This one is\n"
	.string "outstanding!\p"
	.string "…I wish I could\n"
	.string "say that, but I've\p"
	.string "seen a bigger one\n"
	.string "before.$"

LakeOfRageMagikarpHouse_MagikarpHouseBookshelf::
	lockall
	goto Crystal_Std_DifficultBookshelfScript
