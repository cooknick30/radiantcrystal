@ Kurt's Apricorn menu and Crystal's fruit trees, for scripts converted from
@ pret/pokecrystal (porting/crystal_port).

@ special SelectApricornForKurt: the engine's Apricorn menu (src/apricorn_menu.c).
@ VAR_RESULT = the Apricorn given (0 if cancelled); VAR_KURT_GIVEN_APRICORN_QTY = how many.
Crystal_EventScript_SelectApricornForKurt::
	special SelectApricornForKurt
	waitstate
	copyvar VAR_RESULT, VAR_KURT_GIVEN_APRICORN
	return

@ fruittree FRUITTREE_x (engine/events/fruit_trees.asm): VAR_0x8004 = Crystal tree number (1-30).
@ Each tree bears its fruit once a day (daily flags FLAG_FRUIT_TREES_START + n - 1).
Crystal_EventScript_FruitTree::
	lock
	specialvar VAR_0x8005, Crystal_GetFruitTreeItem
	bufferitemname 0, VAR_0x8005
	message Crystal_Text_FruitBearingTree
	waitmessage
	waitbuttonpress
	specialvar VAR_RESULT, Crystal_CheckFruitTree
	compare VAR_RESULT, FALSE
	goto_if_ne Crystal_EventScript_FruitTreeNothingHere
	message Crystal_Text_HeyItsFruit
	waitmessage
	checkitemspace VAR_0x8005, 1
	compare VAR_RESULT, FALSE
	goto_if_eq Crystal_EventScript_FruitTreePackIsFull
	additem VAR_0x8005, 1
	waitbuttonpress
	special Crystal_PickFruitTree
	playfanfare MUS_OBTAIN_ITEM
	message Crystal_Text_ObtainedFruit
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	release
	end

Crystal_EventScript_FruitTreePackIsFull::
	waitbuttonpress
	message Crystal_Text_FruitPackIsFull
	waitmessage
	waitbuttonpress
	closemessage
	release
	end

Crystal_EventScript_FruitTreeNothingHere::
	message Crystal_Text_FruitNothingHere
	waitmessage
	waitbuttonpress
	closemessage
	release
	end

Crystal_Text_FruitBearingTree:
	.string "It's a fruit-\n"
	.string "bearing tree.$"

Crystal_Text_HeyItsFruit:
	.string "Hey! It's\n"
	.string "{STR_VAR_1}!$"

Crystal_Text_ObtainedFruit:
	.string "Obtained\n"
	.string "{STR_VAR_1}!$"

Crystal_Text_FruitPackIsFull:
	.string "But the PACK is\n"
	.string "full…$"

Crystal_Text_FruitNothingHere:
	.string "There's nothing\n"
	.string "here…$"
