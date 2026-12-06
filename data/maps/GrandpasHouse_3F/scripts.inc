@ Grandpa's house, top floor. Uses May's 2F layout as a stand-in.

GrandpasHouse_3F_MapScripts::
	.byte 0

GrandpasHouse_3F_EventScript_Mirror::
	lockall
	msgbox GrandpasHouse_3F_Text_Mirror, MSGBOX_DEFAULT
	message GrandpasHouse_3F_Text_WhichBagColor
	waitmessage
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, GrandpasHouse_3F_Text_Green, GrandpasHouse_3F_Text_Blue, GrandpasHouse_3F_Text_Red, GrandpasHouse_3F_Text_Yellow, GrandpasHouse_3F_Text_Pink, GrandpasHouse_3F_Text_Purple, GrandpasHouse_3F_Text_Black, GrandpasHouse_3F_Text_White
	closemessage
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, GrandpasHouse_3F_EventScript_MirrorEnd
	copyvar VAR_PLAYER_OUTFIT, VAR_RESULT @ only bag color is stored for now
	special RefreshPlayerOutfit
	msgbox GrandpasHouse_3F_Text_LooksGood, MSGBOX_DEFAULT
GrandpasHouse_3F_EventScript_MirrorEnd:
	releaseall
	end

GrandpasHouse_3F_Text_Mirror:
	.string "It's a mirror.\n"
	.string "Time for a change of look?$"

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
