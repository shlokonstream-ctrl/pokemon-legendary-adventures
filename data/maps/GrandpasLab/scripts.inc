@ The lab beside Grandpa's house.
@ Until the first quest is done only one assistant is here. He runs the
@ catching tutorial, gives the Pokedex, then the player picks a starter
@ from five Poke Balls. Lines marked (LINE) are placeholders for Shlok.
@ VAR_GRANDPAS_LAB_STATE: 0 = start, 1 = tutorial + Pokedex done,
@ 2 = starter chosen, 3 = first quest done (other workers come back).

GrandpasLab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GrandpasLab_OnTransition
	.byte 0

GrandpasLab_OnTransition:
	call_if_lt VAR_GRANDPAS_LAB_STATE, 3, GrandpasLab_EventScript_HideWorkers
	call_if_ge VAR_GRANDPAS_LAB_STATE, 3, GrandpasLab_EventScript_ShowWorkers
	call_if_ne VAR_GRANDPAS_LAB_STATE, 1, GrandpasLab_EventScript_HideBalls
	call_if_eq VAR_GRANDPAS_LAB_STATE, 1, GrandpasLab_EventScript_ShowBalls
	end

GrandpasLab_EventScript_HideWorkers::
	setflag FLAG_HIDE_LAB_WORKERS
	return

GrandpasLab_EventScript_ShowWorkers::
	clearflag FLAG_HIDE_LAB_WORKERS
	return

GrandpasLab_EventScript_HideBalls::
	setflag FLAG_HIDE_LAB_STARTER_BALLS
	return

GrandpasLab_EventScript_ShowBalls::
	clearflag FLAG_HIDE_LAB_STARTER_BALLS
	return

GrandpasLab_EventScript_Worker1::
	msgbox GrandpasLab_Text_Worker1, MSGBOX_NPC
	end

GrandpasLab_EventScript_Worker2::
	msgbox GrandpasLab_Text_Worker2, MSGBOX_NPC
	end

@ ---------------- Assistant ----------------
GrandpasLab_EventScript_Assistant::
	lock
	faceplayer
	goto_if_eq VAR_GRANDPAS_LAB_STATE, 0, GrandpasLab_EventScript_Tutorial
	goto_if_eq VAR_GRANDPAS_LAB_STATE, 1, GrandpasLab_EventScript_PickReminder
	msgbox GrandpasLab_Text_AssistantAfter, MSGBOX_DEFAULT
	release
	end

GrandpasLab_EventScript_PickReminder::
	msgbox GrandpasLab_Text_PickAStarter, MSGBOX_DEFAULT
	release
	end

GrandpasLab_EventScript_Tutorial::
	msgbox GrandpasLab_Text_AssistantIntro, MSGBOX_DEFAULT
	msgbox GrandpasLab_Text_TutorialExplain, MSGBOX_DEFAULT
GrandpasLab_EventScript_TutorialBattle::
	special SavePlayerParty
	givemon SPECIES_ZIGZAGOON, 10, move1=MOVE_GROWL, move2=MOVE_TAIL_WHIP, move3=MOVE_NONE, move4=MOVE_NONE
	checkitem ITEM_POKE_BALL, 1
	call_if_eq VAR_RESULT, FALSE, GrandpasLab_EventScript_GiveTutorialBalls
	msgbox GrandpasLab_Text_TutorialGo, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_SKITTY, 3
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	copyvar VAR_0x8008, VAR_RESULT
	special LoadPlayerParty
	lock
	faceplayer
	goto_if_ne VAR_0x8008, B_OUTCOME_CAUGHT, GrandpasLab_EventScript_TutorialRetry
	msgbox GrandpasLab_Text_TutorialDone, MSGBOX_DEFAULT
	call GrandpasLab_EventScript_ReceivePokedex
	msgbox GrandpasLab_Text_AfterPokedex, MSGBOX_DEFAULT
	setvar VAR_GRANDPAS_LAB_STATE, 1
	clearflag FLAG_HIDE_LAB_STARTER_BALLS
	addobject LOCALID_GRANDPAS_LAB_BALL_GROWLITHE
	addobject LOCALID_GRANDPAS_LAB_BALL_WOOPER
	addobject LOCALID_GRANDPAS_LAB_BALL_SHINX
	addobject LOCALID_GRANDPAS_LAB_BALL_SANDILE
	addobject LOCALID_GRANDPAS_LAB_BALL_PIKIPEK
	msgbox GrandpasLab_Text_PickAStarter, MSGBOX_DEFAULT
	release
	end

GrandpasLab_EventScript_GiveTutorialBalls::
	msgbox GrandpasLab_Text_HereAreBalls, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 5
	return

GrandpasLab_EventScript_TutorialRetry::
	msgbox GrandpasLab_Text_TutorialRetry, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, GrandpasLab_EventScript_TutorialBattle
	msgbox GrandpasLab_Text_TutorialLater, MSGBOX_DEFAULT
	release
	end

GrandpasLab_EventScript_ReceivePokedex::
	playfanfare MUS_OBTAIN_ITEM
	message GrandpasLab_Text_ReceivedPokedex
	waitmessage
	waitfanfare
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	return

@ ---------------- Starter Poke Balls ----------------
GrandpasLab_EventScript_BallGrowlithe::
	lock
	showmonpic SPECIES_GROWLITHE, 10, 3
	msgbox GrandpasLab_Text_WantGrowlithe, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, GrandpasLab_EventScript_NotThisOne
	setvar VAR_0x8009, SPECIES_GROWLITHE
	goto GrandpasLab_EventScript_TakeStarter

GrandpasLab_EventScript_BallWooper::
	lock
	showmonpic SPECIES_WOOPER, 10, 3
	msgbox GrandpasLab_Text_WantWooper, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, GrandpasLab_EventScript_NotThisOne
	setvar VAR_0x8009, SPECIES_WOOPER
	goto GrandpasLab_EventScript_TakeStarter

GrandpasLab_EventScript_BallShinx::
	lock
	showmonpic SPECIES_SHINX, 10, 3
	msgbox GrandpasLab_Text_WantShinx, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, GrandpasLab_EventScript_NotThisOne
	setvar VAR_0x8009, SPECIES_SHINX
	goto GrandpasLab_EventScript_TakeStarter

GrandpasLab_EventScript_BallSandile::
	lock
	showmonpic SPECIES_SANDILE, 10, 3
	msgbox GrandpasLab_Text_WantSandile, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, GrandpasLab_EventScript_NotThisOne
	setvar VAR_0x8009, SPECIES_SANDILE
	goto GrandpasLab_EventScript_TakeStarter

GrandpasLab_EventScript_BallPikipek::
	lock
	showmonpic SPECIES_PIKIPEK, 10, 3
	msgbox GrandpasLab_Text_WantPikipek, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, GrandpasLab_EventScript_NotThisOne
	setvar VAR_0x8009, SPECIES_PIKIPEK
	goto GrandpasLab_EventScript_TakeStarter

GrandpasLab_EventScript_NotThisOne::
	release
	end

GrandpasLab_EventScript_TakeStarter::
	givemon VAR_0x8009, 5
	bufferspeciesname STR_VAR_1, VAR_0x8009
	playfanfare MUS_OBTAIN_ITEM
	message GrandpasLab_Text_ReceivedStarter
	waitmessage
	waitfanfare
	setvar VAR_GRANDPAS_LAB_STATE, 2
	setflag FLAG_HIDE_LAB_STARTER_BALLS
	removeobject LOCALID_GRANDPAS_LAB_BALL_GROWLITHE
	removeobject LOCALID_GRANDPAS_LAB_BALL_WOOPER
	removeobject LOCALID_GRANDPAS_LAB_BALL_SHINX
	removeobject LOCALID_GRANDPAS_LAB_BALL_SANDILE
	removeobject LOCALID_GRANDPAS_LAB_BALL_PIKIPEK
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GrandpasLab_EventScript_StarterDone
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
GrandpasLab_EventScript_StarterDone::
	release
	end

@ ---------------- Text ----------------
GrandpasLab_Text_Worker1:
	.string "LAB WORKER: (LINE)$"

GrandpasLab_Text_Worker2:
	.string "LAB WORKER: (LINE)$"

GrandpasLab_Text_AssistantIntro:
	.string "ASSISTANT: (LINE)$"

GrandpasLab_Text_TutorialExplain:
	.string "ASSISTANT: First, let me show you how\n"
	.string "to catch a POKéMON.\p"
	.string "I'll lend you my ZIGZAGOON. Lower the\n"
	.string "wild POKéMON's guard, then throw a\l"
	.string "POKé BALL from your BAG.$"

GrandpasLab_Text_HereAreBalls:
	.string "ASSISTANT: You'll need these.$"

GrandpasLab_Text_TutorialGo:
	.string "ASSISTANT: Here comes one now.\n"
	.string "Give it a try!$"

GrandpasLab_Text_TutorialDone:
	.string "ASSISTANT: Well done! That's how you\n"
	.string "catch POKéMON.\p"
	.string "That one was just for practice, so\n"
	.string "we'll let it go.\p"
	.string "And I'll take my ZIGZAGOON back.\p"
	.string "(LINE)\n"
	.string "Here, this is for you.$"

GrandpasLab_Text_ReceivedPokedex:
	.string "{PLAYER} received the POKéDEX!$"

GrandpasLab_Text_AfterPokedex:
	.string "ASSISTANT: (LINE)$"

GrandpasLab_Text_TutorialRetry:
	.string "ASSISTANT: It got away. Do you want\n"
	.string "to try again?$"

GrandpasLab_Text_TutorialLater:
	.string "ASSISTANT: Talk to me when you're\n"
	.string "ready.$"

GrandpasLab_Text_PickAStarter:
	.string "ASSISTANT: Now choose your first\n"
	.string "partner from these five POKé BALLS.$"

GrandpasLab_Text_AssistantAfter:
	.string "ASSISTANT: (LINE)$"

GrandpasLab_Text_ReceivedStarter:
	.string "{PLAYER} received {STR_VAR_1}!$"

GrandpasLab_Text_WantGrowlithe:
	.string "Do you want GROWLITHE, the\n"
	.string "FIRE-type POKéMON?$"

GrandpasLab_Text_WantWooper:
	.string "Do you want WOOPER, the\n"
	.string "WATER-type POKéMON?$"

GrandpasLab_Text_WantShinx:
	.string "Do you want SHINX, the\n"
	.string "ELECTRIC-type POKéMON?$"

GrandpasLab_Text_WantSandile:
	.string "Do you want SANDILE, the\n"
	.string "GROUND-type POKéMON?$"

GrandpasLab_Text_WantPikipek:
	.string "Do you want PIKIPEK, the\n"
	.string "FLYING-type POKéMON?$"

