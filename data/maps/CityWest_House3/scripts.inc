@ City (name pending). NPC lines are basic generic dialogue (Shlok can replace them).

CityWest_House3_MapScripts::
	.byte 0

CityWest_House3_EventScript_Npc01::
	msgbox CityWest_House3_Text_Npc01, MSGBOX_NPC
	end

CityWest_House3_EventScript_Npc02::
	msgbox CityWest_House3_Text_Npc02, MSGBOX_NPC
	end

CityWest_House3_Text_Npc01:
	.string "Living in a big city is fun, but\nhome is the best.$"

CityWest_House3_Text_Npc02:
	.string "Please don't mind the mess.$"
