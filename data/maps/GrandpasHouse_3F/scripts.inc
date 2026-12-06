@ Grandpa's house, top floor. Uses May's 2F layout as a stand-in.

GrandpasHouse_3F_MapScripts::
	.byte 0

GrandpasHouse_3F_EventScript_Mirror::
	lockall
	msgbox GrandpasHouse_3F_Text_Mirror, MSGBOX_DEFAULT
GrandpasHouse_3F_EventScript_MirrorMenu:
	message GrandpasHouse_3F_Text_WhatToChange
	waitmessage
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, GrandpasHouse_3F_Text_Bag, GrandpasHouse_3F_Text_Hat, GrandpasHouse_3F_Text_Done
	switch VAR_RESULT
	case 0, GrandpasHouse_3F_EventScript_PickBag
	case 1, GrandpasHouse_3F_EventScript_PickHat
	goto GrandpasHouse_3F_EventScript_MirrorEnd

GrandpasHouse_3F_EventScript_PickBag:
	setvar VAR_0x8004, OUTFIT_PART_BAG
	message GrandpasHouse_3F_Text_WhichBagColor
	goto GrandpasHouse_3F_EventScript_PickColor

GrandpasHouse_3F_EventScript_PickHat:
	setvar VAR_0x8004, OUTFIT_PART_HAT
	message GrandpasHouse_3F_Text_WhichHatColor
GrandpasHouse_3F_EventScript_PickColor:
	waitmessage
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, GrandpasHouse_3F_Text_Green, GrandpasHouse_3F_Text_Blue, GrandpasHouse_3F_Text_Red, GrandpasHouse_3F_Text_Yellow, GrandpasHouse_3F_Text_Pink, GrandpasHouse_3F_Text_Purple, GrandpasHouse_3F_Text_Black, GrandpasHouse_3F_Text_White
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, GrandpasHouse_3F_EventScript_MirrorMenu
	copyvar VAR_0x8005, VAR_RESULT
	special SetPlayerOutfitColor
	msgbox GrandpasHouse_3F_Text_LooksGood, MSGBOX_DEFAULT
	goto GrandpasHouse_3F_EventScript_MirrorMenu

GrandpasHouse_3F_EventScript_MirrorEnd:
	closemessage
	releaseall
	end

GrandpasHouse_3F_Text_Mirror:
	.string "It's a mirror.\n"
	.string "Time for a change of look?$"

GrandpasHouse_3F_Text_WhatToChange:
	.string "What would you like to change?$"

GrandpasHouse_3F_Text_WhichHatColor:
	.string "Which color should your hat be?$"

GrandpasHouse_3F_Text_Bag:
	.string "BAG$"
GrandpasHouse_3F_Text_Hat:
	.string "HAT$"
GrandpasHouse_3F_Text_Done:
	.string "DONE$"

GrandpasHouse_3F_Text_WhichBagColor:
	.string "Which color should your bag be?$"

GrandpasHouse_3F_Text_LooksGood:
	.string "Looking good!$"

GrandpasHouse_3F_Text_Green:
	.string "GREEN$"
GrandpasHouse_3F_Text_Blue:
	.string "BLUE$"
GrandpasHouse_3F_Text_Red:
	.string "RED$"
GrandpasHouse_3F_Text_Yellow:
	.string "YELLOW$"
GrandpasHouse_3F_Text_Pink:
	.string "PINK$"
GrandpasHouse_3F_Text_Purple:
	.string "PURPLE$"
GrandpasHouse_3F_Text_Black:
	.string "BLACK$"
GrandpasHouse_3F_Text_White:
	.string "WHITE$"
