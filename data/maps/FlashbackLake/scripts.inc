@ Opening flashback: the player as a kid, walking through the forest with
@ Grandpa to a lake to catch a Dratini. Dialogue by Shlok.
@ Stand-in map (reuses Route 102's layout).
@
@ Positions: the walk starts at the south edge (Grandpa 38,15 / player 38,16)
@ and ends on the shore (Grandpa 39,5 / player 39,6). Feebas surfaces at 40,5,
@ Dratini at 40,3.

.set LOCALID_GRANDPA, LOCALID_FLASHBACK_GRANDPA
.set LOCALID_DRATINI, LOCALID_FLASHBACK_DRATINI
.set LOCALID_FEEBAS, LOCALID_FLASHBACK_FEEBAS

FlashbackLake_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FlashbackLake_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FlashbackLake_OnFrame
	.byte 0

FlashbackLake_OnTransition:
	call_if_eq VAR_STORY_INTRO_STATE, 0, FlashbackLake_EventScript_HideLakeMons
	end

FlashbackLake_EventScript_HideLakeMons::
	setflag FLAG_HIDE_FLASHBACK_DRATINI
	setflag FLAG_HIDE_FLASHBACK_FEEBAS
	return

FlashbackLake_OnFrame:
	map_script_2 VAR_STORY_INTRO_STATE, 0, FlashbackLake_EventScript_Flashback
	.2byte 0

FlashbackLake_EventScript_Flashback::
	lockall
	setvar VAR_STORY_INTRO_STATE, 1
	call FlashbackLake_EventScript_BufferGrandchild
	@ Walking through the forest.
	msgbox FlashbackLake_Text_HowFar, MSGBOX_DEFAULT
	applymovement LOCALID_GRANDPA, FlashbackLake_Movement_Walk4
	applymovement LOCALID_PLAYER, FlashbackLake_Movement_Walk4
	waitmovement 0
	msgbox FlashbackLake_Text_StayClose, MSGBOX_DEFAULT
	applymovement LOCALID_GRANDPA, FlashbackLake_Movement_Walk3
	applymovement LOCALID_PLAYER, FlashbackLake_Movement_Walk3
	waitmovement 0
	msgbox FlashbackLake_Text_Tired, MSGBOX_DEFAULT
	msgbox FlashbackLake_Text_ThereIsTheLake, MSGBOX_DEFAULT
	@ Reaching the lake.
	applymovement LOCALID_GRANDPA, FlashbackLake_Movement_ToShore
	applymovement LOCALID_PLAYER, FlashbackLake_Movement_ToShore
	waitmovement 0
	applymovement LOCALID_GRANDPA, Common_Movement_FaceDown
	waitmovement 0
	msgbox FlashbackLake_Text_BePatient, MSGBOX_DEFAULT
	msgbox FlashbackLake_Text_FishingRod, MSGBOX_DEFAULT
	msgbox FlashbackLake_Text_YesWeWill, MSGBOX_DEFAULT
	@ First cast: a Feebas.
	applymovement LOCALID_GRANDPA, Common_Movement_FaceRight
	waitmovement 0
	call FlashbackLake_EventScript_CastRod
	clearflag FLAG_HIDE_FLASHBACK_FEEBAS
	addobject LOCALID_FEEBAS
	playmoncry SPECIES_FEEBAS, CRY_MODE_NORMAL
	waitmoncry
	msgbox FlashbackLake_Text_IsThatDratini, MSGBOX_DEFAULT
	msgbox FlashbackLake_Text_ThisIsFeebas, MSGBOX_DEFAULT
	playse SE_PUDDLE
	removeobject LOCALID_FEEBAS
	setflag FLAG_HIDE_FLASHBACK_FEEBAS
	delay 30
	@ Something stirs further up the lake.
	clearflag FLAG_HIDE_FLASHBACK_DRATINI
	addobject LOCALID_DRATINI
	applymovement LOCALID_DRATINI, FlashbackLake_Movement_HiddenStir
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox FlashbackLake_Text_SomethingThere, MSGBOX_DEFAULT
	@ Grandpa goes to it and casts again.
	applymovement LOCALID_GRANDPA, FlashbackLake_Movement_GrandpaToSpot
	applymovement LOCALID_PLAYER, FlashbackLake_Movement_PlayerFollow
	waitmovement 0
	call FlashbackLake_EventScript_CastRod
	applymovement LOCALID_DRATINI, FlashbackLake_Movement_Surface
	waitmovement 0
	playmoncry SPECIES_DRATINI, CRY_MODE_NORMAL
	waitmoncry
	playse SE_BALL_THROW
	delay 20
	removeobject LOCALID_DRATINI
	setflag FLAG_HIDE_FLASHBACK_DRATINI
	playse SE_BALL
	delay 40
	playfanfare MUS_EVOLVED
	msgbox FlashbackLake_Text_GrandpaCaughtDratini, MSGBOX_DEFAULT
	waitfanfare
	applymovement LOCALID_GRANDPA, Common_Movement_FaceDown
	waitmovement 0
	msgbox FlashbackLake_Text_ThisIsDratini, MSGBOX_DEFAULT
	@ Back to the present.
	fadescreen FADE_TO_BLACK
	setvar VAR_STORY_INTRO_STATE, 2
	warpsilent MAP_PRESENT_MART, 1, 3
	waitstate
	releaseall
	end

@ STR_VAR_1 = "grandson" or "granddaughter", from the gender the player picked.
FlashbackLake_EventScript_BufferGrandchild::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, FlashbackLake_EventScript_BufferGrandson
	call_if_eq VAR_RESULT, FEMALE, FlashbackLake_EventScript_BufferGranddaughter
	return

FlashbackLake_EventScript_BufferGrandson::
	bufferstring STR_VAR_1, FlashbackLake_Text_Grandson
	return

FlashbackLake_EventScript_BufferGranddaughter::
	bufferstring STR_VAR_1, FlashbackLake_Text_Granddaughter
	return

FlashbackLake_EventScript_CastRod::
	msgbox FlashbackLake_Text_CastRod, MSGBOX_AUTOCLOSE
	playse SE_PUDDLE
	delay 45
	playse SE_PIN
	applymovement LOCALID_GRANDPA, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox FlashbackLake_Text_ABite, MSGBOX_AUTOCLOSE
	return

FlashbackLake_EventScript_Grandpa::
	msgbox FlashbackLake_Text_ThisIsDratini, MSGBOX_NPC
	end

FlashbackLake_Movement_Walk4:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

FlashbackLake_Movement_Walk3:
	walk_up
	walk_up
	walk_up
	step_end

FlashbackLake_Movement_ToShore:
	walk_up
	walk_up
	walk_up
	walk_right
	face_right
	step_end

FlashbackLake_Movement_GrandpaToSpot:
	walk_up
	walk_up
	face_right
	step_end

FlashbackLake_Movement_PlayerFollow:
	delay_16
	walk_up
	face_up
	step_end

@ Only the "!" shows; the Dratini itself stays hidden under the water.
FlashbackLake_Movement_HiddenStir:
	set_invisible
	emote_exclamation_mark
	step_end

FlashbackLake_Movement_Surface:
	set_visible
	walk_in_place_slow_left
	step_end

FlashbackLake_Text_Grandson:
	.string "grandson$"

FlashbackLake_Text_Granddaughter:
	.string "granddaughter$"

FlashbackLake_Text_HowFar:
	.string "{PLAYER}: Ahhhh, how far is this\n"
	.string "lake????$"

FlashbackLake_Text_StayClose:
	.string "GRANDPA: Stay close, {STR_VAR_1}.\n"
	.string "We are almost there.$"

FlashbackLake_Text_Tired:
	.string "{PLAYER}: I feel tired…$"

FlashbackLake_Text_ThereIsTheLake:
	.string "GRANDPA: See? There is the lake I\n"
	.string "was talking about.$"

FlashbackLake_Text_BePatient:
	.string "GRANDPA: Now, now. We have to be\n"
	.string "patient to catch a DRATINI.\p"
	.string "Most of this lake will only have\n"
	.string "MAGIKARP.$"

FlashbackLake_Text_FishingRod:
	.string "{PLAYER}: We will use a fishing rod?$"

FlashbackLake_Text_YesWeWill:
	.string "GRANDPA: Yes, we will.$"

FlashbackLake_Text_CastRod:
	.string "GRANDPA cast his FISHING ROD!$"

FlashbackLake_Text_ABite:
	.string "Oh! A bite!$"

FlashbackLake_Text_IsThatDratini:
	.string "{PLAYER}: So that is what a DRATINI\n"
	.string "looks like?$"

FlashbackLake_Text_ThisIsFeebas:
	.string "GRANDPA: No, {STR_VAR_1}.\n"
	.string "This is a FEEBAS.\p"
	.string "DRATINI looks very different.$"

FlashbackLake_Text_SomethingThere:
	.string "{PLAYER}: Look, Grandpa!\n"
	.string "There is something there!$"

FlashbackLake_Text_GrandpaCaughtDratini:
	.string "GRANDPA caught a DRATINI!$"

FlashbackLake_Text_ThisIsDratini:
	.string "GRANDPA: Now THIS is what a DRATINI\n"
	.string "looks like.$"
