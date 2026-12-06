@ Grandpa's house, ground floor. Stairs lead up to 2F.
@ Uses Brendan's 1F layout. On the first visit the player finds Grandpa's
@ letter on the table; it can be read again from the table afterwards.

GrandpasHouse_1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GrandpasHouse_1F_OnFrame
	.byte 0

GrandpasHouse_1F_OnFrame:
	map_script_2 VAR_STORY_INTRO_STATE, 4, GrandpasHouse_1F_EventScript_FindLetter
	.2byte 0

GrandpasHouse_1F_EventScript_FindLetter::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox GrandpasHouse_1F_Text_LetterOnTable, MSGBOX_DEFAULT
	msgbox GrandpasHouse_1F_Text_GrandpasLetter, MSGBOX_DEFAULT
	setvar VAR_STORY_INTRO_STATE, 5
	releaseall
	end

GrandpasHouse_1F_EventScript_GrandpasLetter::
	msgbox GrandpasHouse_1F_Text_GrandpasLetter, MSGBOX_SIGN
	end

GrandpasHouse_1F_Text_LetterOnTable:
	.string "There's a letter on the table…\p"
	.string "It's from Grandpa!$"

GrandpasHouse_1F_Text_GrandpasLetter:
	.string "{PLAYER},\n"
	.string "if you're reading this, I may have\l"
	.string "passed away.\p"
	.string "I am leaving all my possessions to\n"
	.string "you. I think you can continue my\l"
	.string "work and legacy.\p"
	.string "I spent years away from you on my\n"
	.string "adventures to catch rare POKéMON.\p"
	.string "On some of them you came with me,\n"
	.string "but then your mother forced you\l"
	.string "into the corporate job at the\l"
	.string "POKéMART, and we couldn't spend\l"
	.string "more time together.\p"
	.string "Now that I am gone, my only wish is\n"
	.string "that you continue the work I\l"
	.string "started.\p"
	.string "My lab assistants will give you my\n"
	.string "journal, with all the POKéMON I\l"
	.string "never caught.\p"
	.string "They will teach you about my work,\n"
	.string "and you can start your own\l"
	.string "adventure from there on…\p"
	.string "- Grandpa$"
