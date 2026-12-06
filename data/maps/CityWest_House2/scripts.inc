@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CityWest_House2_MapScripts::
	.byte 0

CityWest_House2_EventScript_Npc01::
	msgbox CityWest_House2_Text_Npc01, MSGBOX_NPC
	end

CityWest_House2_EventScript_Npc02::
	msgbox CityWest_House2_Text_Npc02, MSGBOX_NPC
	end

CityWest_House2_Text_Npc01:
	.string "I was just about to make some tea.$"

CityWest_House2_Text_Npc02:
	.string "My Pokémon loves to nap by the\nwindow.$"
