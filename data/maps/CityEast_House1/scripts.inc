@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CityEast_House1_MapScripts::
	.byte 0

CityEast_House1_EventScript_Npc01::
	msgbox CityEast_House1_Text_Npc01, MSGBOX_NPC
	end

CityEast_House1_EventScript_Npc02::
	msgbox CityEast_House1_Text_Npc02, MSGBOX_NPC
	end

CityEast_House1_Text_Npc01:
	.string "My grandma knits sweaters for our\nPokémon.$"

CityEast_House1_Text_Npc02:
	.string "You look tired. You should rest at\nthe Pokémon Center.$"
