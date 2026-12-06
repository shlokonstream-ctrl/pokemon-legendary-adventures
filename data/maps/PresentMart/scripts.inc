@ Present day: the player is stuck behind the counter at the POKéMART.
@ Stand-in map (reuses the standard Mart layout). Dialogue lines are
@ placeholders marked (LINE n) until Shlok provides the real script.

.set LOCALID_MANAGER, LOCALID_PRESENT_MART_MANAGER

PresentMart_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PresentMart_OnFrame
	.byte 0

PresentMart_OnFrame:
	map_script_2 VAR_STORY_INTRO_STATE, 2, PresentMart_EventScript_Intro
	.2byte 0

PresentMart_EventScript_Intro::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox PresentMart_Text_YearsLater, MSGBOX_DEFAULT
	msgbox PresentMart_Text_Line7, MSGBOX_DEFAULT
	applymovement LOCALID_MANAGER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox PresentMart_Text_Line8, MSGBOX_DEFAULT
	msgbox PresentMart_Text_Line9, MSGBOX_DEFAULT
	setvar VAR_STORY_INTRO_STATE, 3
	releaseall
	end

PresentMart_EventScript_Manager::
	msgbox PresentMart_Text_ManagerIdle, MSGBOX_NPC
	end

PresentMart_EventScript_Customer::
	msgbox PresentMart_Text_CustomerIdle, MSGBOX_NPC
	end

@ Keeps the player inside until we know what happens next.
PresentMart_EventScript_ShiftNotOver::
	lockall
	msgbox PresentMart_Text_ShiftNotOver, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, PresentMart_Movement_StepBack
	waitmovement 0
	releaseall
	end

PresentMart_Movement_StepBack:
	walk_up
	step_end

PresentMart_Text_YearsLater:
	.string "… … …\p"
	.string "Years later…$"

PresentMart_Text_Line7:
	.string "{PLAYER}: (LINE 7)\n"
	.string "Placeholder: thoughts behind the counter.$"

PresentMart_Text_Line8:
	.string "MANAGER: (LINE 8)\n"
	.string "Placeholder: {PLAYER}! Daydreaming again?$"

PresentMart_Text_Line9:
	.string "MANAGER: (LINE 9)\n"
	.string "Placeholder: back to work.$"

PresentMart_Text_ManagerIdle:
	.string "MANAGER: (IDLE LINE)\n"
	.string "Placeholder.$"

PresentMart_Text_CustomerIdle:
	.string "CUSTOMER: (IDLE LINE)\n"
	.string "Placeholder.$"

PresentMart_Text_ShiftNotOver:
	.string "(LINE: can't leave yet)\n"
	.string "Placeholder: my shift isn't over…$"
