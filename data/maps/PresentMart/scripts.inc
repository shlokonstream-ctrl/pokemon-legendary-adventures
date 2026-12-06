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
	@ The manager shows up at the counter.
	applymovement LOCALID_MANAGER, PresentMart_Movement_ManagerToCounter
	waitmovement 0
	msgbox PresentMart_Text_DaydreamingAgain, MSGBOX_DEFAULT
	msgbox PresentMart_Text_HardAtWork, MSGBOX_DEFAULT
	msgbox PresentMart_Text_LetterForYou, MSGBOX_DEFAULT
	giveitem ITEM_LETTER
	setvar VAR_STORY_INTRO_STATE, 3
	@ The letter from Mom.
	call PresentMart_EventScript_BufferSonOrDaughter
	msgbox PresentMart_Text_Letter, MSGBOX_DEFAULT
PresentMart_EventScript_AskGoToGrandpas::
	msgbox PresentMart_Text_GoToGrandpas, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PresentMart_EventScript_AskGoToGrandpas
	fadescreen FADE_TO_BLACK
	setvar VAR_STORY_INTRO_STATE, 4
	warpsilent MAP_GRANDPAS_FOREST, 21, 13
	waitstate
	releaseall
	end

@ STR_VAR_1 = "Son" or "Daughter", from the gender the player picked.
PresentMart_EventScript_BufferSonOrDaughter::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PresentMart_EventScript_BufferSon
	call_if_eq VAR_RESULT, FEMALE, PresentMart_EventScript_BufferDaughter
	return

PresentMart_EventScript_BufferSon::
	bufferstring STR_VAR_1, PresentMart_Text_Son
	return

PresentMart_EventScript_BufferDaughter::
	bufferstring STR_VAR_1, PresentMart_Text_Daughter
	return

PresentMart_Movement_ManagerToCounter:
	walk_up
	walk_up
	walk_up
	face_left
	step_end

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

PresentMart_Text_DaydreamingAgain:
	.string "MANAGER: {PLAYER}!\n"
	.string "Daydreaming again, huh?$"

PresentMart_Text_HardAtWork:
	.string "{PLAYER}: No, sir! Hard at work!!!\p"
	.string "I sold 8 GREAT BALLS today.$"

PresentMart_Text_LetterForYou:
	.string "MANAGER: Here. There is a letter\n"
	.string "for you.$"

PresentMart_Text_Son:
	.string "Son$"

PresentMart_Text_Daughter:
	.string "Daughter$"

PresentMart_Text_Letter:
	.string "To: {PLAYER}\n"
	.string "From: EMILY (Mom)\p"
	.string "{STR_VAR_1}, it is disheartening to\n"
	.string "give you such awful news.\p"
	.string "Your Grandpa passed away this\n"
	.string "morning.\p"
	.string "I wish you would visit his old\n"
	.string "house as soon as you can.\p"
	.string "He has left his possessions\n"
	.string "for you.\p"
	.string "Take care,\n"
	.string "Mom.$"

PresentMart_Text_GoToGrandpas:
	.string "Go to your Grandpa's place?$"

PresentMart_Text_ManagerIdle:
	.string "MANAGER: (IDLE LINE)\n"
	.string "Placeholder.$"

PresentMart_Text_CustomerIdle:
	.string "CUSTOMER: (IDLE LINE)\n"
	.string "Placeholder.$"

PresentMart_Text_ShiftNotOver:
	.string "(LINE: can't leave yet)\n"
	.string "Placeholder: my shift isn't over…$"
