@ Opening flashback: the player as a kid, out with Grandpa to find a Dratini.
@ Stand-in map (reuses Route 102's layout). Dialogue lines are placeholders
@ marked (LINE n) until Shlok provides the real script.

.set LOCALID_GRANDPA, LOCALID_FLASHBACK_GRANDPA
.set LOCALID_DRATINI, LOCALID_FLASHBACK_DRATINI

FlashbackLake_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FlashbackLake_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FlashbackLake_OnFrame
	.byte 0

FlashbackLake_OnTransition:
	call_if_eq VAR_STORY_INTRO_STATE, 0, FlashbackLake_EventScript_HideDratini
	end

FlashbackLake_EventScript_HideDratini::
	setflag FLAG_HIDE_FLASHBACK_DRATINI
	return

FlashbackLake_OnFrame:
	map_script_2 VAR_STORY_INTRO_STATE, 0, FlashbackLake_EventScript_Flashback
	.2byte 0

FlashbackLake_EventScript_Flashback::
	lockall
	setvar VAR_STORY_INTRO_STATE, 1
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox FlashbackLake_Text_Line1, MSGBOX_DEFAULT
	msgbox FlashbackLake_Text_Line2, MSGBOX_DEFAULT
	applymovement LOCALID_GRANDPA, FlashbackLake_Movement_GrandpaToShore
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox FlashbackLake_Text_Line3, MSGBOX_DEFAULT
	@ The Dratini surfaces.
	clearflag FLAG_HIDE_FLASHBACK_DRATINI
	addobject LOCALID_DRATINI
	playmoncry SPECIES_DRATINI, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_GRANDPA, Common_Movement_ExclamationMark
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox FlashbackLake_Text_Line4, MSGBOX_DEFAULT
	msgbox FlashbackLake_Text_Line5, MSGBOX_DEFAULT
	@ TODO(story): who catches the Dratini? For now the scene just ends here.
	applymovement LOCALID_DRATINI, FlashbackLake_Movement_DratiniDive
	waitmovement 0
	removeobject LOCALID_DRATINI
	setflag FLAG_HIDE_FLASHBACK_DRATINI
	msgbox FlashbackLake_Text_Line6, MSGBOX_DEFAULT
	@ Back to the present.
	fadescreen FADE_TO_BLACK
	setvar VAR_STORY_INTRO_STATE, 2
	warpsilent MAP_PRESENT_MART, 1, 3
	waitstate
	releaseall
	end

FlashbackLake_EventScript_Grandpa::
	msgbox FlashbackLake_Text_GrandpaIdle, MSGBOX_NPC
	end

FlashbackLake_Movement_GrandpaToShore:
	walk_up
	walk_right
	face_right
	step_end

FlashbackLake_Movement_DratiniDive:
	delay_16
	walk_in_place_slow_left
	set_invisible
	step_end

FlashbackLake_Text_Line1:
	.string "GRANDPA: (LINE 1)\n"
	.string "{PLAYER}, stay close to me now.$"

FlashbackLake_Text_Line2:
	.string "GRANDPA: (LINE 2)\n"
	.string "Placeholder: why we came to this lake.$"

FlashbackLake_Text_Line3:
	.string "GRANDPA: (LINE 3)\n"
	.string "Placeholder: watch the water…$"

FlashbackLake_Text_Line4:
	.string "GRANDPA: (LINE 4)\n"
	.string "Placeholder: There it is! A DRATINI!$"

FlashbackLake_Text_Line5:
	.string "{PLAYER}: (LINE 5)\n"
	.string "Placeholder: the kid reacts.$"

FlashbackLake_Text_Line6:
	.string "GRANDPA: (LINE 6)\n"
	.string "Placeholder: what Grandpa says after.$"

FlashbackLake_Text_GrandpaIdle:
	.string "GRANDPA: (IDLE LINE)\n"
	.string "Placeholder.$"
