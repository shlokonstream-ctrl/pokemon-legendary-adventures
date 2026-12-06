@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CityWest_Mall_2F_MapScripts::
	.byte 0

CityWest_Mall_2F_EventScript_ClerkLeft::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CityWest_Mall_2F_EventScript_ClerkLeft_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
CityWest_Mall_2F_EventScript_ClerkLeft_Items:
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_MAX_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ETHER
	.2byte ITEM_ELIXIR
	.2byte ITEM_MAX_REPEL
	pokemartlistend

CityWest_Mall_2F_EventScript_ClerkRight::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CityWest_Mall_2F_EventScript_ClerkRight_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
CityWest_Mall_2F_EventScript_ClerkRight_Items:
	.2byte ITEM_NET_BALL
	.2byte ITEM_DIVE_BALL
	.2byte ITEM_NEST_BALL
	.2byte ITEM_REPEAT_BALL
	.2byte ITEM_TIMER_BALL
	.2byte ITEM_LUXURY_BALL
	.2byte ITEM_PREMIER_BALL
	.2byte ITEM_DUSK_BALL
	.2byte ITEM_QUICK_BALL
	.2byte ITEM_HEAL_BALL
	pokemartlistend

CityWest_Mall_2F_EventScript_Npc01::
	msgbox CityWest_Mall_2F_Text_Npc01, MSGBOX_NPC
	end

CityWest_Mall_2F_EventScript_Npc02::
	msgbox CityWest_Mall_2F_Text_Npc02, MSGBOX_NPC
	end

CityWest_Mall_2F_EventScript_Npc03::
	msgbox CityWest_Mall_2F_Text_Npc03, MSGBOX_NPC
	end

CityWest_Mall_2F_EventScript_Npc04::
	msgbox CityWest_Mall_2F_Text_Npc04, MSGBOX_NPC
	end

CityWest_Mall_2F_EventScript_Npc05::
	msgbox CityWest_Mall_2F_Text_Npc05, MSGBOX_NPC
	end

CityWest_Mall_2F_EventScript_Npc06::
	msgbox CityWest_Mall_2F_Text_Npc06, MSGBOX_NPC
	end

CityWest_Mall_2F_EventScript_Npc07::
	msgbox CityWest_Mall_2F_Text_Npc07, MSGBOX_NPC
	end

CityWest_Mall_2F_Text_Npc01:
	.string "I'm just here to stay out of the\nsun.$"

CityWest_Mall_2F_Text_Npc02:
	.string "My mom is still shopping. She's\nbeen here for hours!$"

CityWest_Mall_2F_Text_Npc03:
	.string "Rare Poké Balls are sold upstairs.\nHave a look!$"

CityWest_Mall_2F_Text_Npc04:
	.string "I come here to people-watch. It's\nvery relaxing.$"

CityWest_Mall_2F_Text_Npc05:
	.string "Shopping with your Pokémon is the\nbest!$"

CityWest_Mall_2F_Text_Npc06:
	.string "I can't decide between two things.\nI'll buy both!$"

CityWest_Mall_2F_Text_Npc07:
	.string "This mall is so clean and bright.$"
